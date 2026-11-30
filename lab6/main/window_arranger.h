#pragma once

#include "protocol.h"

class WindowArranger {
    public:
        void arrange(HWND controller, HWND left, HWND right) const;

    private:
        static void place(HWND window, const RECT& area);
};