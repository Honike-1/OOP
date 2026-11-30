#include "params_dialog.h"

#include <algorithm>
#include <locale>
#include <sstream>

namespace {
    constexpr const wchar_t* ClassName = L"Lab6ParamsDialog";
    constexpr const wchar_t* Title = L"Параметри вектора";
    constexpr const wchar_t* InvalidInputText =
        L"Введіть n (ціле число від 1 до 100000), а також Min і Max (дійсні числа).";

    constexpr int ClientWidth = 300;
    constexpr int ClientHeight = 150;
    constexpr int LabelX = 15;
    constexpr int LabelWidth = 90;
    constexpr int EditX = 110;
    constexpr int EditWidth = 170;
    constexpr int RowHeight = 22;
    constexpr int FirstRowY = 15;
    constexpr int RowStep = 32;
    constexpr int ButtonY = 110;
    constexpr int ButtonWidth = 90;
    constexpr int ButtonHeight = 26;
    constexpr int OkButtonX = 55;
    constexpr int CancelButtonX = 155;

    constexpr int IdCountEdit = 101;
    constexpr int IdMinEdit = 102;
    constexpr int IdMaxEdit = 103;

    constexpr int MinCount = 1;
    constexpr int MaxCount = 100000;
}

ParamsDialog::ParamsDialog()
    : instance_(nullptr),
      window_(nullptr),
      countEdit_(nullptr),
      minEdit_(nullptr),
      maxEdit_(nullptr),
      params_{},
      accepted_(false),
      finished_(false) {
}

bool ParamsDialog::show(HINSTANCE instance, HWND parent, Protocol::GenerateParams& result) {
    if (!registerWindowClass(instance)) {
        return false;
    }

    instance_ = instance;
    accepted_ = false;
    finished_ = false;

    const DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    const DWORD exStyle = WS_EX_DLGMODALFRAME;

    RECT frame = { 0, 0, ClientWidth, ClientHeight };
    AdjustWindowRectEx(&frame, style, FALSE, exStyle);
    const int width = frame.right - frame.left;
    const int height = frame.bottom - frame.top;

    RECT parentRect = {};
    GetWindowRect(parent, &parentRect);
    const int x = parentRect.left + ((parentRect.right - parentRect.left) - width) / 2;
    const int y = parentRect.top + ((parentRect.bottom - parentRect.top) - height) / 2;

    window_ = CreateWindowExW(exStyle, ClassName, Title, style, x, y, width, height,
                              parent, nullptr, instance, this);
    if (window_ == nullptr) {
        return false;
    }

    EnableWindow(parent, FALSE);
    ShowWindow(window_, SW_SHOW);
    UpdateWindow(window_);
    SetFocus(countEdit_);

    MSG message;
    while (!finished_) {
        const BOOL status = GetMessageW(&message, nullptr, 0, 0);
        if (status <= 0) {
            if (status == 0) {
                PostQuitMessage(static_cast<int>(message.wParam));
            }
            break;
        }

        if (!IsDialogMessageW(window_, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    EnableWindow(parent, TRUE);
    DestroyWindow(window_);
    window_ = nullptr;

    if (accepted_) {
        result = params_;
    }

    return accepted_;
}

bool ParamsDialog::registerWindowClass(HINSTANCE instance) const {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &ParamsDialog::windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    windowClass.lpszClassName = ClassName;

    if (RegisterClassExW(&windowClass) != 0) {
        return true;
    }

    return GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

LRESULT CALLBACK ParamsDialog::windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    ParamsDialog* self = nullptr;

    if (message == WM_NCCREATE) {
        const CREATESTRUCTW* createInfo = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        self = static_cast<ParamsDialog*>(createInfo->lpCreateParams);
        self->window_ = window;
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else {
        self = reinterpret_cast<ParamsDialog*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    }

    if (self == nullptr) {
        return DefWindowProcW(window, message, wParam, lParam);
    }

    return self->handleMessage(message, wParam, lParam);
}

LRESULT ParamsDialog::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE:
            createControls();
            return 0;

        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                onOk();
            }
            else if (LOWORD(wParam) == IDCANCEL) {
                finished_ = true;
            }
            return 0;

        case WM_CLOSE:
            finished_ = true;
            return 0;

        default:
            return DefWindowProcW(window_, message, wParam, lParam);
    }
}

void ParamsDialog::createControls() {
    const DWORD editStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL;
    const DWORD labelStyle = WS_CHILD | WS_VISIBLE;

    addControl(L"STATIC", L"Кількість n:", labelStyle, 0, LabelX, FirstRowY + 3, LabelWidth, RowHeight, -1);
    countEdit_ = addControl(L"EDIT", L"20", editStyle, WS_EX_CLIENTEDGE,
                            EditX, FirstRowY, EditWidth, RowHeight, IdCountEdit);

    addControl(L"STATIC", L"Min:", labelStyle, 0, LabelX, FirstRowY + RowStep + 3, LabelWidth, RowHeight, -1);
    minEdit_ = addControl(L"EDIT", L"0", editStyle, WS_EX_CLIENTEDGE,
                          EditX, FirstRowY + RowStep, EditWidth, RowHeight, IdMinEdit);

    addControl(L"STATIC", L"Max:", labelStyle, 0, LabelX, FirstRowY + 2 * RowStep + 3, LabelWidth, RowHeight, -1);
    maxEdit_ = addControl(L"EDIT", L"100", editStyle, WS_EX_CLIENTEDGE,
                          EditX, FirstRowY + 2 * RowStep, EditWidth, RowHeight, IdMaxEdit);

    addControl(L"BUTTON", L"Виконати", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 0,
               OkButtonX, ButtonY, ButtonWidth, ButtonHeight, IDOK);
    addControl(L"BUTTON", L"Скасувати", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 0,
               CancelButtonX, ButtonY, ButtonWidth, ButtonHeight, IDCANCEL);
}

HWND ParamsDialog::addControl(const wchar_t* className, const wchar_t* text, DWORD style, DWORD exStyle,
                              int x, int y, int width, int height, int id) {
    HWND control = CreateWindowExW(exStyle, className, text, style, x, y, width, height,
                                   window_, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                   instance_, nullptr);

    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);
    return control;
}

void ParamsDialog::onOk() {
    Protocol::GenerateParams params;

    if (!readParams(params)) {
        MessageBoxW(window_, InvalidInputText, Title, MB_OK | MB_ICONWARNING);
        return;
    }

    params_ = params;
    accepted_ = true;
    finished_ = true;
}

bool ParamsDialog::readParams(Protocol::GenerateParams& params) const {
    if (!parseInt(readText(countEdit_), params.count)
        || !parseDouble(readText(minEdit_), params.minValue)
        || !parseDouble(readText(maxEdit_), params.maxValue)) {
        return false;
    }

    return params.count >= MinCount && params.count <= MaxCount;
}

std::wstring ParamsDialog::readText(HWND control) const {
    const int length = GetWindowTextLengthW(control);
    std::wstring text(static_cast<size_t>(length) + 1, L'\0');
    GetWindowTextW(control, &text[0], length + 1);
    text.resize(static_cast<size_t>(length));
    return text;
}

bool ParamsDialog::parseInt(const std::wstring& text, int& value) {
    std::wistringstream stream(text);
    stream.imbue(std::locale::classic());

    stream >> value;
    if (stream.fail()) {
        return false;
    }

    stream >> std::ws;
    return stream.eof();
}

bool ParamsDialog::parseDouble(const std::wstring& text, double& value) {
    std::wstring normalized(text);
    std::replace(normalized.begin(), normalized.end(), L',', L'.');

    std::wistringstream stream(normalized);
    stream.imbue(std::locale::classic());

    stream >> value;
    if (stream.fail()) {
        return false;
    }

    stream >> std::ws;
    return stream.eof();
}