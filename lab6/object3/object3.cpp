#include "object3.h"

#include "vector_serializer.h"
#include "vector_sorter.h"

#include <string>
#include <vector>

namespace {
    constexpr int WindowWidth = 520;
    constexpr int WindowHeight = 420;
    constexpr const wchar_t* WindowTitle = L"Object3 - Відсортований вектор";
}

Object3Window::Object3Window() : window_(nullptr) {}

bool Object3Window::create(HINSTANCE instance, int showCommand) {
    if (!registerWindowClass(instance)) {
        return false;
    }

    window_ = CreateWindowExW(
        0,
        Protocol::Object3ClassName,
        WindowTitle,
        WS_OVERLAPPEDWINDOW | WS_VSCROLL,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WindowWidth, WindowHeight,
        nullptr, nullptr, instance, this);

    if (window_ == nullptr) {
        return false;
    }

    ShowWindow(window_, showCommand);
    UpdateWindow(window_);
    return true;
}

int Object3Window::run() {
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}

bool Object3Window::registerWindowClass(HINSTANCE instance) const {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &Object3Window::windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = Protocol::Object3ClassName;

    return RegisterClassExW(&windowClass) != 0;
}

LRESULT CALLBACK Object3Window::windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    Object3Window* self = nullptr;

    if (message == WM_NCCREATE) {
        const CREATESTRUCTW* createInfo = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        self = static_cast<Object3Window*>(createInfo->lpCreateParams);
        self->window_ = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else {
        self = reinterpret_cast<Object3Window*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    }

    if (self == nullptr) {
        return DefWindowProcW(window, message, wParam, lParam);
    }

    return self->handleMessage(message, wParam, lParam);
}

LRESULT Object3Window::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == Protocol::MsgSortVector) {
        return onSortVector();
    }

    switch (message) {
        case WM_CREATE:
            table_.attach(window_);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            table_.paint();
            return 0;

        case WM_SIZE:
            table_.onResize();
            return 0;

        case WM_VSCROLL:
            table_.onVerticalScroll(wParam);
            return 0;

        case WM_MOUSEWHEEL:
            table_.onMouseWheel(wParam);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(window_, message, wParam, lParam);
    }
}

LRESULT Object3Window::onSortVector() {
    const ClipboardService clipboard(window_);

    std::wstring text;
    if (!clipboard.readText(text)) {
        return Protocol::ResultFail;
    }

    const std::vector<double> values = VectorSerializer::fromText(text);
    if (values.empty()) {
        return Protocol::ResultFail;
    }

    table_.setValues(VectorSorter::sorted(values));

    return Protocol::ResultOk;
}