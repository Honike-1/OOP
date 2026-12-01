#pragma once

#include <windows.h>
#include <commctrl.h>
#include <functional>

class MyTable {
    private:
        enum { WM_DELETE_ROW = WM_APP + 1 };

        HWND hwnd;
        HWND hList;
        bool suppress;
        std::function<void(int)> onSelect;
        std::function<void(int)> onDelete;

        static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

        void OnCreate(HINSTANCE hInst);
        void OnSize(int w, int h);
        void OnNotify(NMHDR* nm);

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
        int Selected() const;
        void SetOnSelect(std::function<void(int)> cb) { onSelect = cb; }
        void SetOnDelete(std::function<void(int)> cb) { onDelete = cb; }
};