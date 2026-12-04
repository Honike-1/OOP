#include "mainwnd.h"
#include <exception>
#include "OpenFileDialog.h"
#include "resource.h"

namespace App {
    namespace {
        std::wstring Widen(const std::string& text) {
            if (text.empty())
                return std::wstring();

            const int length = MultiByteToWideChar(CP_UTF8, 0, text.c_str(),
                                                   static_cast<int>(text.size()), nullptr, 0);
            std::wstring result(static_cast<size_t>(length), L'\0');
            MultiByteToWideChar(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()),
                                &result[0], length);
            return result;
        }
    }

    MainWindow::MainWindow(HINSTANCE instance)
        : m_instance(instance) {
    }

    std::wstring MainWindow::LoadText(HINSTANCE instance, UINT id) {
        wchar_t buffer[256] = {};
        const int length = LoadStringW(instance, id, buffer, 256);
        return std::wstring(buffer, static_cast<size_t>(length));
    }

    bool MainWindow::RegisterWindowClass() {
        WNDCLASSEXW windowClass = {};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_HREDRAW | CS_VREDRAW;
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = m_instance;
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.hbrBackground = nullptr;
        windowClass.lpszMenuName = MAKEINTRESOURCEW(IDR_MAINFRAME);
        windowClass.lpszClassName = m_className.c_str();
        return RegisterClassExW(&windowClass) != 0;
    }

    bool MainWindow::Create(int showCommand) {
        m_className = LoadText(m_instance, IDS_WINDOW_CLASS);
        m_title = LoadText(m_instance, IDS_APP_TITLE);

        if (!RegisterWindowClass())
            return false;

        m_accelerators = LoadAcceleratorsW(m_instance, MAKEINTRESOURCEW(IDR_MAINFRAME));

        m_window = CreateWindowExW(0, m_className.c_str(), m_title.c_str(),
                                   WS_OVERLAPPEDWINDOW,
                                   CW_USEDEFAULT, 0, 1100, 700,
                                   nullptr, nullptr, m_instance, this);
        if (m_window == nullptr)
            return false;

        ShowWindow(m_window, showCommand);
        UpdateWindow(m_window);
        return true;
    }

    int MainWindow::Run() {
        MSG message;
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (!TranslateAcceleratorW(m_window, m_accelerators, &message)) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        return static_cast<int>(message.wParam);
    }

    LRESULT CALLBACK MainWindow::WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
        MainWindow* self = nullptr;

        if (message == WM_NCCREATE) {
            CREATESTRUCTW* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<MainWindow*>(create->lpCreateParams);
            self->m_window = window;
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(window, GWLP_USERDATA));
        }

        if (self == nullptr)
            return DefWindowProcW(window, message, wParam, lParam);

        return self->HandleMessage(message, wParam, lParam);
    }

    LRESULT MainWindow::HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
        case WM_CREATE:
            m_scroll.Attach(m_window);
            return 0;

        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
                OnSize(LOWORD(lParam), HIWORD(lParam));
            return 0;

        case WM_PAINT:
            OnPaint();
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_COMMAND:
            OnCommand(LOWORD(wParam));
            return 0;

        case WM_HSCROLL:
            m_scroll.HandleScroll(SB_HORZ, LOWORD(wParam));
            return 0;

        case WM_VSCROLL:
            m_scroll.HandleScroll(SB_VERT, LOWORD(wParam));
            return 0;

        case WM_MOUSEWHEEL: {
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (GetKeyState(VK_SHIFT) < 0)
                m_scroll.HandleWheel(-delta, true);
            else
                m_scroll.HandleWheel(delta, false);
            return 0;
        }

        case WM_MOUSEHWHEEL:
            m_scroll.HandleWheel(GET_WHEEL_DELTA_WPARAM(wParam), true);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(m_window, message, wParam, lParam);
        }
    }

    void MainWindow::OnSize(int width, int height) {
        m_scroll.SetClientSize(width, height);
        InvalidateRect(m_window, nullptr, FALSE);
    }

    void MainWindow::OnPaint() {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(m_window, &paint);

        RECT client;
        GetClientRect(m_window, &client);
        m_renderer.Paint(dc, client, m_layout, m_scroll.OffsetX(), m_scroll.OffsetY());

        EndPaint(m_window, &paint);
    }

    void MainWindow::OnCommand(int commandId) {
        switch (commandId) {
        case IDM_FILE_OPEN:
            ChooseProject();
            break;
        case IDM_FILE_EXIT:
            DestroyWindow(m_window);
            break;
        case IDM_VIEW_EXTERNAL:
            ToggleExternal();
            break;
        case IDM_HELP_ABOUT:
            ShowAbout();
            break;
        default:
            break;
        }
    }

    void MainWindow::ChooseProject() {
        OpenFileDialog dialog(m_window);
        if (!dialog.Show())
            return;

        const std::filesystem::path selected = dialog.SelectedPath();
        m_folder = selected.parent_path();
        m_mainFile = selected;
        Reanalyze();
    }

    void MainWindow::Reanalyze() {
        try {
            m_analyzer.Analyze(m_folder, m_mainFile);
        } catch (const std::exception& error) {
            ClearScene();
            ShowError(Widen(error.what()));
            return;
        }

        m_hasProject = true;
        RebuildScene();

        const Analysis::IncludeGraph& graph = m_analyzer.Graph();
        if (graph.HasCycles()) {
            std::wstring text = L"У проєкті виявлено замкнені включення (кількість: ";
            text += std::to_wstring(graph.CyclicEdges().size());
            text += L"). Відповідні стрілки позначено червоним.";
            MessageBoxW(m_window, text.c_str(), m_title.c_str(), MB_OK | MB_ICONWARNING);
        }
    }

    void MainWindow::ClearScene() {
        m_hasProject = false;
        m_layout.Clear();
        m_scroll.SetContentSize(0, 0);
        m_scroll.ResetPosition();
        UpdateTitle();
    }

    void MainWindow::RebuildScene() {
        m_layout.Build(m_analyzer.Graph(), m_analyzer.MainFileIndex());
        m_scroll.SetContentSize(m_layout.ContentWidth(), m_layout.ContentHeight());
        m_scroll.ResetPosition();
        UpdateTitle();
    }

    void MainWindow::ToggleExternal() {
        const bool enable = !m_analyzer.IncludeExternal();
        m_analyzer.SetIncludeExternal(enable);

        UINT flag = MF_UNCHECKED;
        if (enable)
            flag = MF_CHECKED;
        CheckMenuItem(GetMenu(m_window), IDM_VIEW_EXTERNAL, MF_BYCOMMAND | flag);

        if (m_hasProject)
            Reanalyze();
    }

    void MainWindow::UpdateTitle() {
        std::wstring text = m_title;
        if (m_hasProject) {
            text += L" - ";
            text += m_folder.wstring();
        }
        SetWindowTextW(m_window, text.c_str());
    }

    void MainWindow::ShowAbout() const {
        MessageBoxW(m_window,
                    L"Ієрархія #include файлів\n"
                    L"Автоматична побудова залежностей файлів проєктів C++.",
                    m_title.c_str(), MB_OK | MB_ICONINFORMATION);
    }

    void MainWindow::ShowError(const std::wstring& text) const {
        MessageBoxW(m_window, text.c_str(), m_title.c_str(), MB_OK | MB_ICONERROR);
    }
}