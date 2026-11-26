#pragma once
#include "shape.h"

class Line: public virtual Shape {
    protected:
        COLORREF lineColor;
    public:
        Line() : lineColor(RGB(0, 0, 0)) { name = L"Лінія"; };
        void Show(HDC hdc) override;
};