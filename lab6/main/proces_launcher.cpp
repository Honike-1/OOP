#include "proces_launcher.h"

namespace {
    constexpr DWORD StartupTimeoutMs = 5000;
    constexpr DWORD PollIntervalMs = 50;
    constexpr DWORD InputIdleTimeoutMs = 3000;
}

HWND ProcessLauncher::ensureWindow(const wchar_t* className, const wchar_t* executable) const {
    HWND window = FindWindowW(className, nullptr);
    if (window != nullptr) {
        return window;
    }

    if (!launch(executable)) {
        return nullptr;
    }

    return waitForWindow(className);
}

void ProcessLauncher::closeWindow(const wchar_t* className) const {
    HWND window = FindWindowW(className, nullptr);
    if (window != nullptr) {
        PostMessageW(window, WM_CLOSE, 0, 0);
    }
}

std::wstring ProcessLauncher::executablePath(const wchar_t* executable) {
    std::wstring path(MAX_PATH, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, &path[0], static_cast<DWORD>(path.size()));
    path.resize(length);

    const size_t separator = path.find_last_of(L"\\/");
    path.resize(separator == std::wstring::npos ? 0 : separator + 1);

    return path + executable;
}

bool ProcessLauncher::launch(const wchar_t* executable) const {
    const std::wstring path = executablePath(executable);

    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);

    PROCESS_INFORMATION process = {};

    if (!CreateProcessW(path.c_str(), nullptr, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) {
        return false;
    }

    WaitForInputIdle(process.hProcess, InputIdleTimeoutMs);

    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

HWND ProcessLauncher::waitForWindow(const wchar_t* className) const {
    const ULONGLONG deadline = GetTickCount64() + StartupTimeoutMs;

    while (GetTickCount64() < deadline) {
        HWND window = FindWindowW(className, nullptr);
        if (window != nullptr) {
            return window;
        }
        Sleep(PollIntervalMs);
    }

    return nullptr;
}