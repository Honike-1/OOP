#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include "SourceFile.h"

namespace Analysis {
    class IncludeGraph {
    public:
        using Edge = std::pair<size_t, size_t>;

        void Clear();

        size_t AddFile(SourceFile file);
        std::optional<size_t> FindByPath(const std::filesystem::path& path) const;
        std::optional<size_t> FindByFileName(const std::wstring& fileName) const;
        size_t FindOrAddExternal(const std::string& name);

        bool AddEdge(size_t from, size_t to);

        void ComputeLevels();

        size_t Count() const { return m_files.size(); }
        const SourceFile& File(size_t index) const { return m_files[index]; }
        const std::vector<size_t>& Includes(size_t index) const { return m_includes[index]; }

        int  MaxLevel() const { return m_maxLevel; }
        bool HasCycles() const { return !m_cyclicEdges.empty(); }
        const std::vector<Edge>& CyclicEdges() const { return m_cyclicEdges; }

    private:
        enum class VisitState { NotVisited, InProgress, Done };

        void Visit(size_t node, std::vector<VisitState>& state);

        static std::wstring PathKey(const std::filesystem::path& path);
        static std::wstring ExternalKey(const std::string& name);
        static std::wstring ToLower(std::wstring text);

        std::vector<SourceFile> m_files;
        std::vector<std::vector<size_t>> m_includes;
        std::map<std::wstring, size_t> m_index;
        std::vector<Edge> m_cyclicEdges;
        int m_maxLevel = 0;
    };
}