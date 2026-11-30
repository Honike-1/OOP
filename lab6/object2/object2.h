#pragma once

#include "clipboard_service.h"
#include "protocol.h"
#include "table_view.h"
#include "vector_generator.h"

class Object2Window {
    public:
        Object2Window();

        bool create(HINSTANCE instance, int showCommand);
        int run();

    private:
        static LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

        LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);
        LRESULT onCopyData(const COPYDATASTRUCT* data);
        bool registerWindowClass(HINSTANCE instance) const;

        HWND window_;
        TableView table_;
        VectorGenerator generator_;
};