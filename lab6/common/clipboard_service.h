#pragma once

#include "protocol.h"
#include <string>

class ClipboardService {
    public:
        explicit ClipboardService(HWND owner);

        bool writeText(const std::wstring& text) const;
        bool readText(std::wstring& text) const;

    private:
        HWND owner_;
};