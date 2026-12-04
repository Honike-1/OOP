#pragma once

#include "framework.h"
#include "SceneLayout.h"

namespace Viewer {
    class SceneRenderer {
    public:
        SceneRenderer();
        ~SceneRenderer();

        SceneRenderer(const SceneRenderer&) = delete;
        SceneRenderer& operator=(const SceneRenderer&) = delete;

        void Paint(HDC target, const RECT& client, const SceneLayout& layout,
                   int offsetX, int offsetY) const;

    private:
        void DrawEdges(HDC dc, const SceneLayout& layout, int offsetX, int offsetY) const;
        void DrawEdge(HDC dc, const SceneNode& includer, const SceneNode& included,
                      bool isCyclic, int offsetX, int offsetY) const;
        void DrawArrowHead(HDC dc, const POINT& from, const POINT& to) const;
        void DrawNodes(HDC dc, const RECT& client, const SceneLayout& layout,
                       int offsetX, int offsetY) const;
        void DrawHint(HDC dc, const RECT& client) const;
        HBRUSH BrushFor(Analysis::FileKind kind) const;

        HFONT m_font;
        HBRUSH m_backgroundBrush;
        HBRUSH m_sourceBrush;
        HBRUSH m_headerBrush;
        HBRUSH m_resourceBrush;
        HBRUSH m_externalBrush;
        HBRUSH m_edgeBrush;
        HBRUSH m_cyclicBrush;
        HPEN m_nodePen;
        HPEN m_mainPen;
        HPEN m_edgePen;
        HPEN m_cyclicPen;
    };
}