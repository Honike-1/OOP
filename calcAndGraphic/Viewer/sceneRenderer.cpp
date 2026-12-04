#include "SceneRenderer.h"
#include <cmath>

namespace Viewer {
    namespace {
        constexpr double ArrowSize = 10.0;
        constexpr double ArrowSpread = 0.45;
    }

    SceneRenderer::SceneRenderer() {
        m_font = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

        m_backgroundBrush = CreateSolidBrush(RGB(255, 255, 255));
        m_sourceBrush = CreateSolidBrush(RGB(189, 215, 238));
        m_headerBrush = CreateSolidBrush(RGB(198, 224, 180));
        m_resourceBrush = CreateSolidBrush(RGB(255, 217, 153));
        m_externalBrush = CreateSolidBrush(RGB(224, 224, 224));
        m_edgeBrush = CreateSolidBrush(RGB(70, 70, 70));
        m_cyclicBrush = CreateSolidBrush(RGB(210, 30, 30));

        m_nodePen = CreatePen(PS_SOLID, 1, RGB(90, 90, 90));
        m_mainPen = CreatePen(PS_SOLID, 3, RGB(20, 60, 160));
        m_edgePen = CreatePen(PS_SOLID, 1, RGB(70, 70, 70));
        m_cyclicPen = CreatePen(PS_SOLID, 2, RGB(210, 30, 30));
    }

    SceneRenderer::~SceneRenderer() {
        DeleteObject(m_font);
        DeleteObject(m_backgroundBrush);
        DeleteObject(m_sourceBrush);
        DeleteObject(m_headerBrush);
        DeleteObject(m_resourceBrush);
        DeleteObject(m_externalBrush);
        DeleteObject(m_edgeBrush);
        DeleteObject(m_cyclicBrush);
        DeleteObject(m_nodePen);
        DeleteObject(m_mainPen);
        DeleteObject(m_edgePen);
        DeleteObject(m_cyclicPen);
    }

    HBRUSH SceneRenderer::BrushFor(Analysis::FileKind kind) const {
        switch (kind) {
        case Analysis::FileKind::Source:
            return m_sourceBrush;
        case Analysis::FileKind::Header:
            return m_headerBrush;
        case Analysis::FileKind::Resource:
            return m_resourceBrush;
        default:
            return m_externalBrush;
        }
    }

    void SceneRenderer::Paint(HDC target, const RECT& client, const SceneLayout& layout,
                              int offsetX, int offsetY) const {
        const int width = client.right - client.left;
        const int height = client.bottom - client.top;
        if (width <= 0 || height <= 0)
            return;

        HDC memoryDc = CreateCompatibleDC(target);
        HBITMAP bitmap = CreateCompatibleBitmap(target, width, height);
        HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);
        HGDIOBJ oldFont = SelectObject(memoryDc, m_font);

        const RECT local = { 0, 0, width, height };
        FillRect(memoryDc, &local, m_backgroundBrush);
        SetBkMode(memoryDc, TRANSPARENT);

        if (layout.IsEmpty()) {
            DrawHint(memoryDc, local);
        } else {
            DrawEdges(memoryDc, layout, offsetX, offsetY);
            DrawNodes(memoryDc, local, layout, offsetX, offsetY);
        }

        BitBlt(target, client.left, client.top, width, height, memoryDc, 0, 0, SRCCOPY);

        SelectObject(memoryDc, oldFont);
        SelectObject(memoryDc, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(memoryDc);
    }

    void SceneRenderer::DrawHint(HDC dc, const RECT& client) const {
        RECT area = client;
        SetTextColor(dc, RGB(120, 120, 120));
        DrawTextW(dc, L"Виберіть меню Файл - Відкрити..., щоб побудувати #include-ієрархію",
                  -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }

    void SceneRenderer::DrawEdges(HDC dc, const SceneLayout& layout, int offsetX, int offsetY) const {
        const std::vector<SceneNode>& nodes = layout.Nodes();

        for (const SceneEdge& edge : layout.Edges()) {
            DrawEdge(dc, nodes[edge.Includer()], nodes[edge.Included()],
                     edge.IsCyclic(), offsetX, offsetY);
        }
    }

    void SceneRenderer::DrawEdge(HDC dc, const SceneNode& includer, const SceneNode& included,
                                 bool isCyclic, int offsetX, int offsetY) const {
        HPEN pen = m_edgePen;
        HBRUSH brush = m_edgeBrush;
        if (isCyclic) {
            pen = m_cyclicPen;
            brush = m_cyclicBrush;
        }

        HGDIOBJ oldPen = SelectObject(dc, pen);
        HGDIOBJ oldBrush = SelectObject(dc, brush);

        POINT from;
        from.x = included.CenterX() - offsetX;
        from.y = included.Top() - offsetY;

        POINT to;
        to.x = includer.CenterX() - offsetX;
        to.y = includer.Bottom() - offsetY;

        MoveToEx(dc, from.x, from.y, nullptr);
        LineTo(dc, to.x, to.y);
        DrawArrowHead(dc, from, to);

        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
    }

    void SceneRenderer::DrawArrowHead(HDC dc, const POINT& from, const POINT& to) const {
        const double angle = std::atan2(static_cast<double>(to.y - from.y),
                                        static_cast<double>(to.x - from.x));

        POINT head[3];
        head[0] = to;
        head[1].x = to.x - std::lround(ArrowSize * std::cos(angle - ArrowSpread));
        head[1].y = to.y - std::lround(ArrowSize * std::sin(angle - ArrowSpread));
        head[2].x = to.x - std::lround(ArrowSize * std::cos(angle + ArrowSpread));
        head[2].y = to.y - std::lround(ArrowSize * std::sin(angle + ArrowSpread));

        Polygon(dc, head, 3);
    }

    void SceneRenderer::DrawNodes(HDC dc, const RECT& client, const SceneLayout& layout,
                                  int offsetX, int offsetY) const {
        HGDIOBJ oldPen = SelectObject(dc, m_nodePen);
        HGDIOBJ oldBrush = SelectObject(dc, m_sourceBrush);
        SetTextColor(dc, RGB(30, 30, 30));

        for (const SceneNode& node : layout.Nodes()) {
            RECT box;
            box.left = node.X() - offsetX;
            box.top = node.Y() - offsetY;
            box.right = box.left + node.Width();
            box.bottom = box.top + node.Height();

            RECT visible;
            if (!IntersectRect(&visible, &box, &client))
                continue;

            if (node.IsMain())
                SelectObject(dc, m_mainPen);
            else
                SelectObject(dc, m_nodePen);
            SelectObject(dc, BrushFor(node.Kind()));

            RoundRect(dc, box.left, box.top, box.right, box.bottom, 8, 8);

            RECT textArea = box;
            InflateRect(&textArea, -4, 0);
            DrawTextW(dc, node.Title().c_str(), -1, &textArea,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        }

        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
    }
}