#include "window_arranger.h"

namespace {
    constexpr int ControllerHeight = 150;
}

void WindowArranger::arrange(HWND controller, HWND left, HWND right) const {
    RECT work = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);

    const int middle = work.left + (work.right - work.left) / 2;
    const int rowTop = work.top + ControllerHeight;

    const RECT controllerArea = { work.left, work.top, work.right, rowTop };
    const RECT leftArea = { work.left, rowTop, middle, work.bottom };
    const RECT rightArea = { middle, rowTop, work.right, work.bottom };

    place(controller, controllerArea);
    place(left, leftArea);
    place(right, rightArea);
}

void WindowArranger::place(HWND window, const RECT& area) {
    if (IsIconic(window) || IsZoomed(window)) {
        ShowWindow(window, SW_RESTORE);
    }

    SetWindowPos(window, nullptr,
                 area.left, area.top,
                 area.right - area.left, area.bottom - area.top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}