#pragma once

#include "coordinator.h"
#include "params_dialog.h"
#include "protocol.h"

class MainWindow {
    public:
        MainWindow();

        bool create(HINSTANCE instance, int showCommand);
        int run();

    private:
        static LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

        LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);
        bool registerWindowClass(HINSTANCE instance) const;
        HMENU createMenu() const;

        void onRunCommand();
        void onPaint();

        HINSTANCE instance_;
        HWND window_;
        Coordinator coordinator_;
        ParamsDialog dialog_;
};