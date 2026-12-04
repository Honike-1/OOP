#include "SourceFile.h"
#include <algorithm>
#include <cwctype>

namespace Analysis {
    SourceFile::SourceFile(std::filesystem::path path, FileKind kind)
        : m_path(std::move(path)), m_kind(kind) {}

    FileKind SourceFile::KindFromPath(const std::filesystem::path& path) {
        std::wstring ext = path.extension().wstring();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);

        if (ext == L".h")  return FileKind::Header;
        if (ext == L".rc") return FileKind::Resource;
        return FileKind::Source;
    }

    void SourceFile::SetDirectives(std::vector<IncludeDirective> directives) {
        m_directives = std::move(directives);
    }
}