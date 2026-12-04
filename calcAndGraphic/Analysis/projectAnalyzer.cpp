#include "ProjectAnalyzer.h"
#include <stdexcept>
#include "TextFileReader.h"

namespace fs = std::filesystem;

namespace Analysis {
    void ProjectAnalyzer::Analyze(const fs::path& folder, const fs::path& mainFile) {
        m_graph.Clear();
        m_mainIndex.reset();
        m_folder = fs::absolute(folder);

        const std::vector<fs::path> paths = m_scanner.Scan(m_folder);
        if (paths.empty())
            throw std::runtime_error("У папці немає файлів *.cpp, *.h, *.rc");

        LoadFiles(paths);
        const size_t projectFileCount = m_graph.Count();
        ResolveIncludes(projectFileCount);
        m_graph.ComputeLevels();

        if (!mainFile.empty())
            m_mainIndex = m_graph.FindByPath(mainFile);
        if (!m_mainIndex)
            m_mainIndex = DetectMainFile();
    }

    void ProjectAnalyzer::LoadFiles(const std::vector<fs::path>& paths) {
        for (const fs::path& path : paths) {
            const std::string text = TextFileReader::ReadAll(path);

            SourceFile file(path, SourceFile::KindFromPath(path));
            file.SetDirectives(m_parser.Parse(text));
            file.SetEntryPoint(ContainsEntryPoint(text));
            m_graph.AddFile(std::move(file));
        }
    }

    void ProjectAnalyzer::ResolveIncludes(size_t projectFileCount) {
        for (size_t i = 0; i < projectFileCount; ++i) {
            const std::vector<IncludeDirective> directives = m_graph.File(i).Directives();

            for (const IncludeDirective& directive : directives) {
                const std::optional<size_t> target = ResolveDirective(i, directive);
                if (target)
                    m_graph.AddEdge(i, *target);
            }
        }
    }

    std::optional<size_t> ProjectAnalyzer::ResolveDirective(size_t includerIndex, const IncludeDirective& directive) {
        const fs::path relative(directive.Name());

        if (!directive.IsSystem()) {
            const fs::path includerDir = m_graph.File(includerIndex).Path().parent_path();

            if (auto found = m_graph.FindByPath(includerDir / relative))
                return found;
            if (auto found = m_graph.FindByPath(m_folder / relative))
                return found;
        }

        if (auto found = m_graph.FindByFileName(relative.filename().wstring()))
            return found;

        if (m_includeExternal)
            return m_graph.FindOrAddExternal(directive.Name());

        return std::nullopt;
    }

    std::optional<size_t> ProjectAnalyzer::DetectMainFile() const {
        for (size_t i = 0; i < m_graph.Count(); ++i) {
            const SourceFile& file = m_graph.File(i);
            if (file.Kind() == FileKind::Source && file.HasEntryPoint())
                return i;
        }
        for (size_t i = 0; i < m_graph.Count(); ++i) {
            if (m_graph.File(i).Kind() == FileKind::Source)
                return i;
        }
        return std::nullopt;
    }

    bool ProjectAnalyzer::ContainsEntryPoint(const std::string& text) {
        return text.find("main(") != std::string::npos ||
               text.find("main (") != std::string::npos ||
               text.find("WinMain(") != std::string::npos ||
               text.find("WinMain (") != std::string::npos;
    }
}