#pragma once

#include <optional>
#include <string>
#include <vector>
#include "IncludeGraph.h"
#include "SceneEdge.h"
#include "SceneNode.h"

namespace Viewer {
    struct LayoutMetrics {
        int charWidth = 8;
        int minNodeWidth = 100;
        int textPadding = 28;
        int nodeHeight = 32;
        int horizontalGap = 24;
        int verticalGap = 80;
        int margin = 30;
    };

    class SceneLayout {
    public:
        explicit SceneLayout(const LayoutMetrics& metrics = LayoutMetrics());

        void Build(const Analysis::IncludeGraph& graph, std::optional<size_t> mainIndex);
        void Clear();

        bool IsEmpty() const { return m_nodes.empty(); }
        const std::vector<SceneNode>& Nodes() const { return m_nodes; }
        const std::vector<SceneEdge>& Edges() const { return m_edges; }
        int ContentWidth() const { return m_contentWidth; }
        int ContentHeight() const { return m_contentHeight; }

    private:
        using Row = std::vector<size_t>;

        void CreateNodes(const Analysis::IncludeGraph& graph, std::optional<size_t> mainIndex);
        std::vector<Row> GroupByRows(const Analysis::IncludeGraph& graph) const;
        void PlaceRows(const Analysis::IncludeGraph& graph, std::vector<Row>& rows);
        void OrderRow(const Analysis::IncludeGraph& graph, Row& row, const std::vector<bool>& placed) const;
        double Barycenter(const Analysis::IncludeGraph& graph, size_t index, const std::vector<bool>& placed) const;
        int RowWidth(const Row& row) const;
        void AssignPositions(const Row& row, size_t rowNumber, int maxRowWidth);
        void CreateEdges(const Analysis::IncludeGraph& graph);
        int NodeWidth(const std::wstring& title) const;
        static bool IsCyclic(const Analysis::IncludeGraph& graph, size_t includer, size_t included);

        LayoutMetrics m_metrics;
        std::vector<SceneNode> m_nodes;
        std::vector<SceneEdge> m_edges;
        int m_contentWidth = 0;
        int m_contentHeight = 0;
    };
}