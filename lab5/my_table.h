#pragma once

#include <windows.h>
#include <commctrl.h>

class MyTable {
    private:
        HWND hwnd;
        HWND hList;

        static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

        void OnCreate(HINSTANCE hInst);
        void OnSize(int w, int h);

    public:
        MyTable();
        ~MyTable();

        MyTable(const MyTable&) = delete;
        MyTable& operator=(const MyTable&) = delete;

        bool Open(HWND owner);
        void Close();
        bool IsOpen() const { return hwnd != nullptr; }

        void Clear();
        void AddRow(const wchar_t* name, long x1, long y1, long x2, long y2);
};