#pragma once

#include "protocol.h"

#include <string>

class ProcessLauncher {
    public:
        HWND ensureWindow(const wchar_t* className, const wchar_t* executable) const;
        void closeWindow(const wchar_t* className) const;

    private:
        static std::wstring executablePath(const wchar_t* executable);

        bool launch(const wchar_t* executable) const;
        HWND waitForWindow(const wchar_t* className) const;
};