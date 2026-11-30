#pragma once

#include "clipboard_service.h"
#include "protocol.h"
#include "table_view.h"

class Object3Window {
    public:
        Object3Window();

        bool create(HINSTANCE instance, int showCommand);
        int run();

    private:
        static LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

        LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);
        LRESULT onSortVector();
        bool registerWindowClass(HINSTANCE instance) const;

        HWND window_;
        TableView table_;
};