#include "SceneLayout.h"
#include <algorithm>

namespace Viewer {
    SceneLayout::SceneLayout(const LayoutMetrics& metrics)
        : m_metrics(metrics) {
    }

    void SceneLayout::Clear() {
        m_nodes.clear();
        m_edges.clear();
        m_contentWidth = 0;
        m_contentHeight = 0;
    }

    void SceneLayout::Build(const Analysis::IncludeGraph& graph, std::optional<size_t> mainIndex) {
        Clear();
        if (graph.Count() == 0)
            return;

        CreateNodes(graph, mainIndex);
        std::vector<Row> rows = GroupByRows(graph);
        PlaceRows(graph, rows);
        CreateEdges(graph);
    }

    int SceneLayout::NodeWidth(const std::wstring& title) const {
        const int textWidth = static_cast<int>(title.size()) * m_metrics.charWidth;
        return std::max(m_metrics.minNodeWidth, textWidth + m_metrics.textPadding);
    }

    void SceneLayout::CreateNodes(const Analysis::IncludeGraph& graph, std::optional<size_t> mainIndex) {
        for (size_t i = 0; i < graph.Count(); ++i) {
            const Analysis::SourceFile& file = graph.File(i);

            bool isMain = false;
            if (mainIndex && *mainIndex == i)
                isMain = true;

            SceneNode node(file.Name(), file.Kind(), file.Level(), isMain);
            node.SetSize(NodeWidth(node.Title()), m_metrics.nodeHeight);
            m_nodes.push_back(std::move(node));
        }
    }

    std::vector<SceneLayout::Row> SceneLayout::GroupByRows(const Analysis::IncludeGraph& graph) const {
        const int maxLevel = graph.MaxLevel();
        std::vector<Row> rows(static_cast<size_t>(maxLevel) + 1);

        for (size_t i = 0; i < m_nodes.size(); ++i) {
            const int rowNumber = maxLevel - m_nodes[i].Level();
            rows[static_cast<size_t>(rowNumber)].push_back(i);
        }
        return rows;
    }

    int SceneLayout::RowWidth(const Row& row) const {
        if (row.empty())
            return 0;

        int total = m_metrics.horizontalGap * static_cast<int>(row.size() - 1);
        for (size_t index : row)
            total += m_nodes[index].Width();
        return total;
    }

    void SceneLayout::PlaceRows(const Analysis::IncludeGraph& graph, std::vector<Row>& rows) {
        int maxRowWidth = 0;
        for (const Row& row : rows)
            maxRowWidth = std::max(maxRowWidth, RowWidth(row));

        std::vector<bool> placed(m_nodes.size(), false);
        for (size_t r = rows.size(); r > 0; --r) {
            const size_t rowNumber = r - 1;
            OrderRow(graph, rows[rowNumber], placed);
            AssignPositions(rows[rowNumber], rowNumber, maxRowWidth);

            for (size_t index : rows[rowNumber])
                placed[index] = true;
        }

        const int rowCount = static_cast<int>(rows.size());
        m_contentWidth = maxRowWidth + 2 * m_metrics.margin;
        m_contentHeight = rowCount * m_metrics.nodeHeight
                        + (rowCount - 1) * m_metrics.verticalGap
                        + 2 * m_metrics.margin;
    }

    double SceneLayout::Barycenter(const Analysis::IncludeGraph& graph, size_t index,
                                   const std::vector<bool>& placed) const {
        double sum = 0.0;
        int count = 0;

        for (size_t child : graph.Includes(index)) {
            if (!placed[child])
                continue;
            sum += m_nodes[child].CenterX();
            ++count;
        }

        if (count == 0)
            return 0.0;
        return sum / count;
    }

    void SceneLayout::OrderRow(const Analysis::IncludeGraph& graph, Row& row,
                               const std::vector<bool>& placed) const {
        struct Key {
            double weight;
            size_t index;
        };

        std::vector<Key> keys;
        for (size_t index : row)
            keys.push_back(Key{ Barycenter(graph, index, placed), index });

        std::sort(keys.begin(), keys.end(), [this](const Key& a, const Key& b) {
            if (a.weight != b.weight)
                return a.weight < b.weight;
            return m_nodes[a.index].Title() < m_nodes[b.index].Title();
        });

        for (size_t i = 0; i < row.size(); ++i)
            row[i] = keys[i].index;
    }

    void SceneLayout::AssignPositions(const Row& row, size_t rowNumber, int maxRowWidth) {
        int x = m_metrics.margin + (maxRowWidth - RowWidth(row)) / 2;
        const int y = m_metrics.margin
                    + static_cast<int>(rowNumber) * (m_metrics.nodeHeight + m_metrics.verticalGap);

        for (size_t index : row) {
            m_nodes[index].SetPosition(x, y);
            x += m_nodes[index].Width() + m_metrics.horizontalGap;
        }
    }

    bool SceneLayout::IsCyclic(const Analysis::IncludeGraph& graph, size_t includer, size_t included) {
        for (const Analysis::IncludeGraph::Edge& edge : graph.CyclicEdges()) {
            if (edge.first == includer && edge.second == included)
                return true;
        }
        return false;
    }

    void SceneLayout::CreateEdges(const Analysis::IncludeGraph& graph) {
        for (size_t includer = 0; includer < graph.Count(); ++includer) {
            for (size_t included : graph.Includes(includer))
                m_edges.emplace_back(includer, included, IsCyclic(graph, includer, included));
        }
    }
}