#pragma once

#include <filesystem>
#include <string>
#include "framework.h"
#include "ProjectAnalyzer.h"
#include "SceneLayout.h"
#include "SceneRenderer.h"
#include "ScrollController.h"

namespace App {
    class MainWindow {
    public:
        explicit MainWindow(HINSTANCE instance);

        MainWindow(const MainWindow&) = delete;
        MainWindow& operator=(const MainWindow&) = delete;

        bool Create(int showCommand);
        int Run();

    private:
        static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
        static std::wstring LoadText(HINSTANCE instance, UINT id);

        LRESULT HandleMessage(UINT message, WPARAM wParam, LPARAM lParam);
        bool RegisterWindowClass();

        void OnSize(int width, int height);
        void OnPaint();
        void OnCommand(int commandId);

        void ChooseProject();
        void Reanalyze();
        void ClearScene();
        void RebuildScene();
        void ToggleExternal();
        void UpdateTitle();
        void ShowAbout() const;
        void ShowError(const std::wstring& text) const;

        HINSTANCE m_instance;
        HWND m_window = nullptr;
        HACCEL m_accelerators = nullptr;
        std::wstring m_className;
        std::wstring m_title;
        Analysis::ProjectAnalyzer m_analyzer;
        Viewer::SceneLayout m_layout;
        Viewer::SceneRenderer m_renderer;
        Viewer::ScrollController m_scroll;
        std::filesystem::path m_folder;
        std::filesystem::path m_mainFile;
        bool m_hasProject = false;
    };
}