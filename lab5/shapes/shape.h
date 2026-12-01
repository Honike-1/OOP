#pragma once

#include <windows.h>

class Shape {
    protected:
        long xs, ys, xf, yf;
        bool rubber;
        bool selected;
        const wchar_t* name;
        HPEN CreateShapePen(COLORREF color) const;

    public:
        Shape() : xs(0), ys(0), xf(0), yf(0), rubber(false), selected(false), name(L"") {};
        virtual ~Shape() {};

        void Set(long x1, long y1, long x2, long y2);
        void Get(long& x1, long& y1, long& x2, long& y2) const {
            x1 = xs; y1 = ys; x2 = xf; y2 = yf;
        }
        const wchar_t* Name() const { return name; }

        void SetSelected(bool s) { selected = s; }
        bool IsSelected() const { return selected; }

        virtual void Show(HDC hdc) = 0;
        void Draw(HDC hdc);
};