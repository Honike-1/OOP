#include "ScrollController.h"
#include <algorithm>

namespace Viewer {
    void ScrollController::Attach(HWND window) {
        m_window = window;
    }

    ScrollController::Axis& ScrollController::AxisFor(int bar) {
        if (bar == SB_HORZ)
            return m_horizontal;
        return m_vertical;
    }

    int ScrollController::MaxPosition(const Axis& axis) const {
        return std::max(0, axis.content - axis.page);
    }

    int ScrollController::Clamp(const Axis& axis, int value) const {
        return std::min(std::max(value, 0), MaxPosition(axis));
    }

    void ScrollController::SetContentSize(int width, int height) {
        m_horizontal.content = width;
        m_vertical.content = height;
        m_horizontal.pos = Clamp(m_horizontal, m_horizontal.pos);
        m_vertical.pos = Clamp(m_vertical, m_vertical.pos);
        UpdateAllBars();
    }

    void ScrollController::SetClientSize(int width, int height) {
        m_horizontal.page = width;
        m_vertical.page = height;
        m_horizontal.pos = Clamp(m_horizontal, m_horizontal.pos);
        m_vertical.pos = Clamp(m_vertical, m_vertical.pos);
        UpdateAllBars();
    }

    void ScrollController::ResetPosition() {
        m_horizontal.pos = 0;
        m_vertical.pos = 0;
        UpdateAllBars();
        if (m_window)
            InvalidateRect(m_window, nullptr, FALSE);
    }

    void ScrollController::UpdateBar(int bar) {
        if (!m_window)
            return;

        const Axis& axis = AxisFor(bar);

        SCROLLINFO info = {};
        info.cbSize = sizeof(info);
        info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        info.nMin = 0;
        info.nMax = std::max(axis.content - 1, 0);
        info.nPage = static_cast<UINT>(std::max(axis.page, 0));
        info.nPos = axis.pos;
        SetScrollInfo(m_window, bar, &info, TRUE);
    }

    void ScrollController::UpdateAllBars() {
        UpdateBar(SB_HORZ);
        UpdateBar(SB_VERT);
    }

    int ScrollController::TrackPosition(int bar) const {
        SCROLLINFO info = {};
        info.cbSize = sizeof(info);
        info.fMask = SIF_TRACKPOS;
        GetScrollInfo(m_window, bar, &info);
        return info.nTrackPos;
    }

    void ScrollController::MoveTo(int bar, int newPos) {
        Axis& axis = AxisFor(bar);
        newPos = Clamp(axis, newPos);
        if (newPos == axis.pos)
            return;

        axis.pos = newPos;
        UpdateBar(bar);
        InvalidateRect(m_window, nullptr, FALSE);
    }

    void ScrollController::HandleScroll(int bar, int code) {
        Axis& axis = AxisFor(bar);
        int newPos = axis.pos;

        switch (code) {
        case SB_LINEUP:
            newPos -= LineStep;
            break;
        case SB_LINEDOWN:
            newPos += LineStep;
            break;
        case SB_PAGEUP:
            newPos -= axis.page;
            break;
        case SB_PAGEDOWN:
            newPos += axis.page;
            break;
        case SB_TOP:
            newPos = 0;
            break;
        case SB_BOTTOM:
            newPos = MaxPosition(axis);
            break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION:
            newPos = TrackPosition(bar);
            break;
        default:
            return;
        }
        MoveTo(bar, newPos);
    }

    void ScrollController::HandleWheel(int delta, bool horizontal) {
        const int amount = delta * WheelStep / WHEEL_DELTA;

        if (horizontal)
            MoveTo(SB_HORZ, m_horizontal.pos + amount);
        else
            MoveTo(SB_VERT, m_vertical.pos - amount);
    }
}