#pragma once
#include "shape.h"

class Point: public Shape {
    public:
        Point() { name = L"Крапка"; }
        void Show(HDC hdc) override;
};