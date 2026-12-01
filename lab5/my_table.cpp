#include "my_table.h"

#pragma comment(lib, "comctl32.lib")

namespace {
    const wchar_t TABLE_CLASS[] = L"MyTableWnd";

    struct ColInfo {
        const wchar_t* title;
        int width;
    };

    const ColInfo kCols[] = {
        { L"№", 40 },
        { L"Фігура", 130 },
        { L"X1", 55 },
        { L"Y1", 55 },
        { L"X2", 55 },
        { L"Y2", 55 },
    };
    const int kColCount = sizeof(kCols) / sizeof(kCols[0]);
}

MyTable::MyTable() : hwnd(nullptr), hList(nullptr), suppress(false) {}

MyTable::~MyTable() {
    Close();
}

bool MyTable::Open(HWND owner) {
    if (hwnd) return true;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtrW(owner, GWLP_HINSTANCE);

    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSW wc = { 0 };
    if (!GetClassInfoW(hInst, TABLE_CLASS, &wc)) {
        wc.lpfnWndProc = MyTable::WndProc;
        wc.hInstance = hInst;
        wc.lpszClassName = TABLE_CLASS;
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        if (!RegisterClassW(&wc)) return false;
    }

    hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW,
        TABLE_CLASS,
        L"Таблиця об'єктів",
        WS_POPUPWINDOW | WS_CAPTION | WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT, 420, 300,
        owner, NULL, hInst, this
    );
    if (!hwnd) return false;

    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    UpdateWindow(hwnd);
    return true;
}

void MyTable::Close() {
    if (hwnd) DestroyWindow(hwnd);
}

void MyTable::Clear() {
    if (!hList) return;
    suppress = true;
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    suppress = false;
}

int MyTable::Selected() const {
    if (!hList) return -1;
    return (int)SendMessageW(hList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
}

void MyTable::AddRow(const wchar_t* name, long x1, long y1, long x2, long y2) {
    if (!hList) return;

    suppress = true;

    int idx = (int)SendMessageW(hList, LVM_GETITEMCOUNT, 0, 0);

    wchar_t buf[32];
    wsprintfW(buf, L"%d", idx + 1);

    LVITEMW item = { 0 };
    item.mask = LVIF_TEXT;
    item.iItem = idx;
    item.pszText = buf;
    SendMessageW(hList, LVM_INSERTITEMW, 0, (LPARAM)&item);

    const wchar_t* texts[kColCount - 1];
    wchar_t nums[4][32];
    wsprintfW(nums[0], L"%ld", x1);
    wsprintfW(nums[1], L"%ld", y1);
    wsprintfW(nums[2], L"%ld", x2);
    wsprintfW(nums[3], L"%ld", y2);
    texts[0] = name;
    texts[1] = nums[0];
    texts[2] = nums[1];
    texts[3] = nums[2];
    texts[4] = nums[3];

    for (int c = 1; c < kColCount; ++c) {
        LVITEMW sub = { 0 };
        sub.iSubItem = c;
        sub.pszText = const_cast<LPWSTR>(texts[c - 1]);
        SendMessageW(hList, LVM_SETITEMTEXTW, idx, (LPARAM)&sub);
    }

    suppress = false;
}

LRESULT CALLBACK MyTable::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MyTable* self = nullptr;

    if (msg == WM_NCCREATE) {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lParam;
        self = (MyTable*)cs->lpCreateParams;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)self);
        self->hwnd = hwnd;
    } else {
        self = (MyTable*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    }

    if (self) {
        LRESULT r = self->HandleMessage(msg, wParam, lParam);
        if (msg == WM_NCDESTROY) {
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        }
        return r;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT MyTable::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            OnCreate(((CREATESTRUCTW*)lParam)->hInstance);
            return 0;
        case WM_SIZE:
            OnSize(LOWORD(lParam), HIWORD(lParam));
            return 0;
        case WM_NOTIFY:
            OnNotify((NMHDR*)lParam);
            return 0;
        case WM_DELETE_ROW:
            if (onDelete) onDelete((int)wParam);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            hList = nullptr;
            hwnd = nullptr;
            if (onSelect) onSelect(-1);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void MyTable::OnCreate(HINSTANCE hInst) {
    hList = CreateWindowExW(
        WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        0, 0, 0, 0,
        hwnd, (HMENU)(INT_PTR)1, hInst, NULL);

    SendMessageW(hList, LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
                 LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    for (int i = 0; i < kColCount; ++i) {
        LVCOLUMNW col = { 0 };
        col.mask = LVCF_TEXT | LVCF_WIDTH;
        col.pszText = const_cast<LPWSTR>(kCols[i].title);
        col.cx = kCols[i].width;
        SendMessageW(hList, LVM_INSERTCOLUMNW, i, (LPARAM)&col);
    }
}

void MyTable::OnSize(int w, int h) {
    if (hList) MoveWindow(hList, 0, 0, w, h, TRUE);
}

void MyTable::OnNotify(NMHDR* nm) {
    if (!hList || nm->hwndFrom != hList) return;

    if (nm->code == LVN_ITEMCHANGED) {
        NMLISTVIEW* lv = (NMLISTVIEW*)nm;
        if (suppress || !(lv->uChanged & LVIF_STATE)) return;

        if ((lv->uOldState ^ lv->uNewState) & LVIS_SELECTED) {
            if (onSelect) onSelect(Selected());
        }
    } else if (nm->code == LVN_KEYDOWN) {
        NMLVKEYDOWN* kd = (NMLVKEYDOWN*)nm;
        if (kd->wVKey == VK_DELETE) {
            int sel = Selected();
            // відкладаємо: таблиця буде перебудована поза обробником сповіщення
            if (sel >= 0) PostMessageW(hwnd, WM_DELETE_ROW, (WPARAM)sel, 0);
        }
    }
}