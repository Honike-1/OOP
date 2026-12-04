#pragma once

#include <cstddef>

namespace Viewer {
    class SceneEdge {
    public:
        SceneEdge(size_t includer, size_t included, bool isCyclic)
            : m_includer(includer), m_included(included), m_isCyclic(isCyclic) {}

        size_t Includer() const { return m_includer; }
        size_t Included() const { return m_included; }
        bool IsCyclic() const { return m_isCyclic; }

    private:
        size_t m_includer;
        size_t m_included;
        bool   m_isCyclic;
    };
}