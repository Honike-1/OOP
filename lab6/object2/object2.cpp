#include "object2.h"
#include "vector_serializer.h"

#include <cstring>
#include <vector>

namespace {
    constexpr int WindowWidth = 520;
    constexpr int WindowHeight = 420;
    constexpr const wchar_t* WindowTitle = L"Object2 - Вектор (double)";
}

Object2Window::Object2Window() : window_(nullptr) {}

bool Object2Window::create(HINSTANCE instance, int showCommand) {
    if (!registerWindowClass(instance)) {
        return false;
    }

    window_ = CreateWindowExW(
        0,
        Protocol::Object2ClassName,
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

int Object2Window::run() {
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}

bool Object2Window::registerWindowClass(HINSTANCE instance) const {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &Object2Window::windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = Protocol::Object2ClassName;

    return RegisterClassExW(&windowClass) != 0;
}

LRESULT CALLBACK Object2Window::windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    Object2Window* self = nullptr;

    if (message == WM_NCCREATE) {
        const CREATESTRUCTW* createInfo = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        self = static_cast<Object2Window*>(createInfo->lpCreateParams);
        self->window_ = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else {
        self = reinterpret_cast<Object2Window*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    }

    if (self == nullptr) {
        return DefWindowProcW(window, message, wParam, lParam);
    }

    return self->handleMessage(message, wParam, lParam);
}

LRESULT Object2Window::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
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

        case WM_COPYDATA:
            return onCopyData(reinterpret_cast<const COPYDATASTRUCT*>(lParam));

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(window_, message, wParam, lParam);
    }
}

LRESULT Object2Window::onCopyData(const COPYDATASTRUCT* data) {
    if (data == nullptr
        || data->dwData != Protocol::CommandGenerate
        || data->cbData != sizeof(Protocol::GenerateParams)) {
        return Protocol::ResultFail;
    }

    Protocol::GenerateParams params;
    std::memcpy(&params, data->lpData, sizeof(params));

    const std::vector<double> values =
        generator_.generate(params.count, params.minValue, params.maxValue);

    if (values.empty()) {
        return Protocol::ResultFail;
    }

    table_.setValues(values);

    const ClipboardService clipboard(window_);
    const std::wstring text = VectorSerializer::toText(values);

    return clipboard.writeText(text) ? Protocol::ResultOk : Protocol::ResultFail;
}