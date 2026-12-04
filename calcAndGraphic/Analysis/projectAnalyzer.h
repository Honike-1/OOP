#pragma once

#include <filesystem>
#include <optional>
#include "IncludeGraph.h"
#include "IncludeParser.h"
#include "ProjectScanner.h"

namespace Analysis {
    class ProjectAnalyzer {
    public:
        void Analyze(const std::filesystem::path& folder,
                     const std::filesystem::path& mainFile = {});

        const IncludeGraph& Graph() const { return m_graph; }
        const std::filesystem::path& Folder() const { return m_folder; }
        std::optional<size_t> MainFileIndex() const { return m_mainIndex; }

        bool IncludeExternal() const { return m_includeExternal; }
        void SetIncludeExternal(bool value) { m_includeExternal = value; }

    private:
        void LoadFiles(const std::vector<std::filesystem::path>& paths);
        void ResolveIncludes(size_t projectFileCount);
        std::optional<size_t> ResolveDirective(size_t includerIndex,
                                               const IncludeDirective& directive);
        std::optional<size_t> DetectMainFile() const;
        static bool ContainsEntryPoint(const std::string& text);

        ProjectScanner m_scanner;
        IncludeParser m_parser;
        IncludeGraph m_graph;
        std::filesystem::path m_folder;
        std::optional<size_t> m_mainIndex;
        bool m_includeExternal = true;
    };
}