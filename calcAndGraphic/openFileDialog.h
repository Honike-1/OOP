#pragma once

#include <filesystem>
#include "framework.h"

namespace App {
    class OpenFileDialog {
    public:
        explicit OpenFileDialog(HWND owner)
            : m_owner(owner) {}

        bool Show();
        const std::filesystem::path& SelectedPath() const { return m_selected; }

    private:
        HWND m_owner;
        std::filesystem::path m_selected;
    };
}