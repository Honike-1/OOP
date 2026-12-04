#pragma once

#include <string>
#include <utility>
#include "SourceFile.h"

namespace Viewer {
    class SceneNode {
    public:
        SceneNode(std::wstring title, Analysis::FileKind kind, int level, bool isMain)
            : m_title(std::move(title)), m_kind(kind), m_level(level), m_isMain(isMain) {}

        const std::wstring& Title() const { return m_title; }
        Analysis::FileKind Kind() const { return m_kind; }
        int Level() const { return m_level; }
        bool IsMain() const { return m_isMain; }

        void SetPosition(int x, int y) {
            m_x = x;
            m_y = y;
        }

        void SetSize(int width, int height) {
            m_width = width;
            m_height = height;
        }

        int X() const { return m_x; }
        int Y() const { return m_y; }
        int Width() const { return m_width; }
        int Height() const { return m_height; }

        int Top() const { return m_y; }
        int Bottom() const { return m_y + m_height; }
        int CenterX() const { return m_x + m_width / 2; }

    private:
        std::wstring m_title;
        Analysis::FileKind m_kind;
        int m_level;
        bool m_isMain;
        int m_x = 0;
        int m_y = 0;
        int m_width = 0;
        int m_height = 0;
    };
}