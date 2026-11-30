#include "mainwnd.h"

namespace {
    constexpr const wchar_t* ClassName = L"Lab6MainWindow";
    constexpr const wchar_t* Title = L"Lab6 - Менеджер";
    constexpr const wchar_t* Hint = L"Оберіть пункт меню Файл - Виконати завдання";

    constexpr int WindowWidth = 700;
    constexpr int WindowHeight = 150;

    constexpr UINT IdRun = 1001;
    constexpr UINT IdExit = 1002;
}

MainWindow::MainWindow() : instance_(nullptr), window_(nullptr) {}

bool MainWindow::create(HINSTANCE instance, int showCommand) {
    instance_ = instance;

    if (!registerWindowClass(instance)) {
        return false;
    }

    window_ = CreateWindowExW(
        0, ClassName, Title,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WindowWidth, WindowHeight,
        nullptr, createMenu(), instance, this);

    if (window_ == nullptr) {
        return false;
    }

    ShowWindow(window_, showCommand);
    UpdateWindow(window_);
    return true;
}

int MainWindow::run() {
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}

bool MainWindow::registerWindowClass(HINSTANCE instance) const {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &MainWindow::windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = ClassName;

    return RegisterClassExW(&windowClass) != 0;
}

HMENU MainWindow::createMenu() const {
    HMENU fileMenu = CreatePopupMenu();
    AppendMenuW(fileMenu, MF_STRING, IdRun, L"Виконати завдання...");
    AppendMenuW(fileMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fileMenu, MF_STRING, IdExit, L"Вихід");

    HMENU menuBar = CreateMenu();
    AppendMenuW(menuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(fileMenu), L"Файл");

    return menuBar;
}

LRESULT CALLBACK MainWindow::windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    MainWindow* self = nullptr;

    if (message == WM_NCCREATE) {
        const CREATESTRUCTW* createInfo = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        self = static_cast<MainWindow*>(createInfo->lpCreateParams);
        self->window_ = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else {
        self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    }

    if (self == nullptr) {
        return DefWindowProcW(window, message, wParam, lParam);
    }

    return self->handleMessage(message, wParam, lParam);
}

LRESULT MainWindow::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_COMMAND:
            if (LOWORD(wParam) == IdRun) {
                onRunCommand();
            }
            else if (LOWORD(wParam) == IdExit) {
                DestroyWindow(window_);
            }
            return 0;

        case WM_PAINT:
            onPaint();
            return 0;

        case WM_DESTROY:
            coordinator_.shutdown();
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(window_, message, wParam, lParam);
    }
}

void MainWindow::onRunCommand() {
    Protocol::GenerateParams params = {};

    if (!dialog_.show(instance_, window_, params)) {
        return;
    }

    const Coordinator::Status status = coordinator_.execute(window_, params);

    if (status != Coordinator::Status::Success) {
        MessageBoxW(window_, Coordinator::describe(status), Title, MB_OK | MB_ICONERROR);
    }
}

void MainWindow::onPaint() {
    PAINTSTRUCT paintStruct;
    HDC dc = BeginPaint(window_, &paintStruct);

    RECT client;
    GetClientRect(window_, &client);

    HGDIOBJ oldFont = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, Hint, -1, &client, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont);

    EndPaint(window_, &paintStruct);
}