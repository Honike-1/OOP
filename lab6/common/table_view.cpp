#include "table_view.h"
#include <algorithm>
#include <iomanip>
#include <locale>
#include <sstream>

namespace {
    constexpr int CellWidth = 110;
    constexpr int CellHeight = 24;
    constexpr int Margin = 10;
    constexpr int CellPadding = 8;
    constexpr int WheelLines = 3;
    constexpr int ValuePrecision = 4;
}

TableView::TableView() : window_(nullptr), font_(nullptr), scrollPosition_(0) {
    font_ = CreateFontW(
        -16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
}

TableView::~TableView() {
    if (font_ != nullptr) {
        DeleteObject(font_);
    }
}

void TableView::attach(HWND window) {
    window_ = window;
    updateScrollBar();
}

void TableView::setValues(const std::vector<double>& values) {
    values_ = values;
    scrollPosition_ = 0;
    updateScrollBar();
    InvalidateRect(window_, nullptr, TRUE);
}

void TableView::paint() {
    PAINTSTRUCT paintStruct;
    HDC dc = BeginPaint(window_, &paintStruct);

    RECT client;
    GetClientRect(window_, &client);

    HDC buffer = CreateCompatibleDC(dc);
    HBITMAP bitmap = CreateCompatibleBitmap(dc, client.right, client.bottom);
    HGDIOBJ oldBitmap = SelectObject(buffer, bitmap);

    FillRect(buffer, &client, reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
    drawCells(buffer, client);

    BitBlt(dc, 0, 0, client.right, client.bottom, buffer, 0, 0, SRCCOPY);

    SelectObject(buffer, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(buffer);

    EndPaint(window_, &paintStruct);
}

void TableView::onResize() {
    updateScrollBar();
    InvalidateRect(window_, nullptr, FALSE);
}

void TableView::onVerticalScroll(WPARAM wParam) {
    SCROLLINFO info = {};
    info.cbSize = sizeof(info);
    info.fMask = SIF_ALL;
    GetScrollInfo(window_, SB_VERT, &info);

    int position = info.nPos;

    switch (LOWORD(wParam)) {
        case SB_LINEUP:
            position -= CellHeight;
            break;
        case SB_LINEDOWN:
            position += CellHeight;
            break;
        case SB_PAGEUP:
            position -= static_cast<int>(info.nPage);
            break;
        case SB_PAGEDOWN:
            position += static_cast<int>(info.nPage);
            break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION:
            position = info.nTrackPos;
            break;
        case SB_TOP:
            position = 0;
            break;
        case SB_BOTTOM:
            position = maxScroll();
            break;
        default:
            break;
    }

    scrollTo(position);
}

void TableView::onMouseWheel(WPARAM wParam) {
    const int notches = GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;
    scrollTo(scrollPosition_ - notches * CellHeight * WheelLines);
}

int TableView::columnCount(int clientWidth) const {
    return (std::max)(1, (clientWidth - 2 * Margin) / CellWidth);
}

int TableView::contentHeight(int clientWidth) const {
    const int columns = columnCount(clientWidth);
    const int count = static_cast<int>(values_.size());
    const int rows = (count + columns - 1) / columns;
    return rows * CellHeight + 2 * Margin;
}

int TableView::maxScroll() const {
    RECT client;
    GetClientRect(window_, &client);

    const int clientHeight = static_cast<int>(client.bottom);
    const int clientWidth = static_cast<int>(client.right);

    return (std::max)(0, contentHeight(clientWidth) - clientHeight);
}

void TableView::updateScrollBar() {
    if (window_ == nullptr) {
        return;
    }

    RECT client;
    GetClientRect(window_, &client);

    scrollPosition_ = std::clamp(scrollPosition_, 0, maxScroll());

    SCROLLINFO info = {};
    info.cbSize = sizeof(info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 0;
    info.nMax = contentHeight(client.right) - 1;
    info.nPage = static_cast<UINT>(client.bottom);
    info.nPos = scrollPosition_;
    SetScrollInfo(window_, SB_VERT, &info, TRUE);
}

void TableView::scrollTo(int position) {
    const int clamped = std::clamp(position, 0, maxScroll());
    if (clamped == scrollPosition_) {
        return;
    }

    scrollPosition_ = clamped;
    updateScrollBar();
    InvalidateRect(window_, nullptr, FALSE);
}

void TableView::drawCells(HDC dc, const RECT& client) const {
    HGDIOBJ oldFont = SelectObject(dc, font_);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, GetSysColor(COLOR_WINDOWTEXT));

    const int columns = columnCount(client.right);
    const int count = static_cast<int>(values_.size());

    for (int index = 0; index < count; ++index) {
        const int row = index / columns;
        const int column = index % columns;

        RECT cell;
        cell.left = Margin + column * CellWidth;
        cell.top = Margin + row * CellHeight - scrollPosition_;
        cell.right = cell.left + CellWidth - CellPadding;
        cell.bottom = cell.top + CellHeight;

        if (cell.bottom < 0) {
            continue;
        }
        if (cell.top > client.bottom) {
            break;
        }

        const std::wstring text = formatValue(values_[index]);
        DrawTextW(dc, text.c_str(), -1, &cell, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    SelectObject(dc, oldFont);
}

std::wstring TableView::formatValue(double value) {
    std::wostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(ValuePrecision) << value;
    return stream.str();
}