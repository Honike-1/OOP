#pragma once

#include "protocol.h"

#include <string>
#include <vector>

class TableView {
    public:
        TableView();
        ~TableView();

        TableView(const TableView&) = delete;
        TableView& operator=(const TableView&) = delete;

        void attach(HWND window);
        void setValues(const std::vector<double>& values);

        void paint();
        void onResize();
        void onVerticalScroll(WPARAM wParam);
        void onMouseWheel(WPARAM wParam);

    private:
        int columnCount(int clientWidth) const;
        int contentHeight(int clientWidth) const;
        int maxScroll() const;

        void updateScrollBar();
        void scrollTo(int position);
        void drawCells(HDC dc, const RECT& client) const;

        static std::wstring formatValue(double value);

        HWND window_;
        HFONT font_;
        std::vector<double> values_;
        int scrollPosition_;
};