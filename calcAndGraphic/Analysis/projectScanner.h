#pragma once

#include <filesystem>
#include <vector>

namespace Analysis {
    class ProjectScanner {
    public:
        std::vector<std::filesystem::path> Scan(const std::filesystem::path& folder) const;

    private:
        static bool IsProjectFile(const std::filesystem::path& path);
    };
}