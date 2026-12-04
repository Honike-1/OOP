#pragma once

#include "framework.h"

namespace Viewer {
    class ScrollController {
    public:
        void Attach(HWND window);

        void SetContentSize(int width, int height);
        void SetClientSize(int width, int height);
        void ResetPosition();

        void HandleScroll(int bar, int code);
        void HandleWheel(int delta, bool horizontal);

        int OffsetX() const { return m_horizontal.pos; }
        int OffsetY() const { return m_vertical.pos; }

    private:
        struct Axis {
            int content = 0;
            int page = 0;
            int pos = 0;
        };

        static constexpr int LineStep = 30;
        static constexpr int WheelStep = 90;

        Axis& AxisFor(int bar);
        int MaxPosition(const Axis& axis) const;
        int Clamp(const Axis& axis, int value) const;
        int TrackPosition(int bar) const;
        void MoveTo(int bar, int newPos);
        void UpdateBar(int bar);
        void UpdateAllBars();

        HWND m_window = nullptr;
        Axis m_horizontal;
        Axis m_vertical;
    };
}