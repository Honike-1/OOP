#pragma once

#include "protocol.h"

#include <string>

class ParamsDialog {
    public:
        ParamsDialog();

        bool show(HINSTANCE instance, HWND parent, Protocol::GenerateParams& result);

    private:
        static LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

        LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);
        bool registerWindowClass(HINSTANCE instance) const;

        void createControls();
        HWND addControl(const wchar_t* className, const wchar_t* text, DWORD style, DWORD exStyle,
                        int x, int y, int width, int height, int id);

        void onOk();
        bool readParams(Protocol::GenerateParams& params) const;
        std::wstring readText(HWND control) const;

        static bool parseInt(const std::wstring& text, int& value);
        static bool parseDouble(const std::wstring& text, double& value);

        HINSTANCE instance_;
        HWND window_;
        HWND countEdit_;
        HWND minEdit_;
        HWND maxEdit_;
        Protocol::GenerateParams params_;
        bool accepted_;
        bool finished_;
};