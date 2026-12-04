#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include "IncludeDirective.h"

namespace Analysis {
    enum class FileKind {
        Source,
        Header,
        Resource,
        External
    };

    class SourceFile {
    public:
        SourceFile(std::filesystem::path path, FileKind kind);

        static FileKind KindFromPath(const std::filesystem::path& path);

        const std::filesystem::path& Path() const { return m_path; }
        std::wstring Name() const { return m_path.filename().wstring(); }
        FileKind Kind() const { return m_kind; }

        const std::vector<IncludeDirective>& Directives() const { return m_directives; }
        void SetDirectives(std::vector<IncludeDirective> directives);

        bool HasEntryPoint() const { return m_hasEntryPoint; }
        void SetEntryPoint(bool value) { m_hasEntryPoint = value; }

        int Level() const { return m_level; }
        void SetLevel(int level) { m_level = level; }

    private:
        std::filesystem::path m_path;
        FileKind m_kind;
        std::vector<IncludeDirective> m_directives;
        bool m_hasEntryPoint = false;
        int m_level = 0;
    };
}