#include "point.h"

void Point::Show(HDC hdc) {
    int r;
    COLORREF color;

    if (selected) {
        r = 4;
        color = RGB(255, 0, 0);
    } else {
        r = 2;
        color = RGB(0, 0, 0);
    }

    for (int dx = -r; dx <= r; dx++) {
        for (int dy = -r; dy <= r; dy++) {
            SetPixel(hdc, xs + dx, ys + dy, color);
        }
    }
}