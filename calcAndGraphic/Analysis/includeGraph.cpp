#include "IncludeGraph.h"
#include <algorithm>
#include <cwctype>

namespace fs = std::filesystem;

namespace Analysis {
    void IncludeGraph::Clear() {
        m_files.clear();
        m_includes.clear();
        m_index.clear();
        m_cyclicEdges.clear();
        m_maxLevel = 0;
    }

    std::wstring IncludeGraph::ToLower(std::wstring text) {
        std::transform(text.begin(), text.end(), text.begin(), ::towlower);
        return text;
    }

    std::wstring IncludeGraph::PathKey(const fs::path& path) {
        return ToLower(fs::absolute(path).lexically_normal().generic_wstring());
    }

    std::wstring IncludeGraph::ExternalKey(const std::string& name) {
        return L"<ext>:" + ToLower(fs::path(name).generic_wstring());
    }

    size_t IncludeGraph::AddFile(SourceFile file) {
        std::wstring key;
        if (file.Kind() == FileKind::External) {
            key = ExternalKey(file.Path().generic_string());
        } else {
            key = PathKey(file.Path());
        }

        const size_t index = m_files.size();
        m_files.push_back(std::move(file));
        m_includes.emplace_back();
        m_index[std::move(key)] = index;
        return index;
    }

    std::optional<size_t> IncludeGraph::FindByPath(const fs::path& path) const {
        auto it = m_index.find(PathKey(path));
        if (it == m_index.end())
            return std::nullopt;
        return it->second;
    }

    std::optional<size_t> IncludeGraph::FindByFileName(const std::wstring& fileName) const {
        const std::wstring wanted = ToLower(fileName);
        for (size_t i = 0; i < m_files.size(); ++i) {
            if (m_files[i].Kind() != FileKind::External &&
                ToLower(m_files[i].Name()) == wanted)
                return i;
        }
        return std::nullopt;
    }

    size_t IncludeGraph::FindOrAddExternal(const std::string& name) {
        auto it = m_index.find(ExternalKey(name));
        if (it != m_index.end())
            return it->second;
        return AddFile(SourceFile(fs::path(name), FileKind::External));
    }

    bool IncludeGraph::AddEdge(size_t from, size_t to) {
        auto& list = m_includes[from];
        if (std::find(list.begin(), list.end(), to) != list.end())
            return false;
        list.push_back(to);
        return true;
    }

    void IncludeGraph::ComputeLevels() {
        m_cyclicEdges.clear();
        m_maxLevel = 0;

        std::vector<VisitState> state(m_files.size(), VisitState::NotVisited);
        for (size_t i = 0; i < m_files.size(); ++i) {
            if (state[i] == VisitState::NotVisited)
                Visit(i, state);
        }

        for (const SourceFile& file : m_files)
            m_maxLevel = std::max(m_maxLevel, file.Level());
    }

    void IncludeGraph::Visit(size_t node, std::vector<VisitState>& state) {
        state[node] = VisitState::InProgress;
        int level = 0;

        for (size_t child : m_includes[node]) {
            if (state[child] == VisitState::InProgress) {
                m_cyclicEdges.emplace_back(node, child);
                continue;
            }
            if (state[child] == VisitState::NotVisited)
                Visit(child, state);

            level = std::max(level, m_files[child].Level() + 1);
        }

        m_files[node].SetLevel(level);
        state[node] = VisitState::Done;
    }
}