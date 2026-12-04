#include "ProjectScanner.h"
#include <algorithm>
#include <cwctype>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace Analysis {
    std::vector<fs::path> ProjectScanner::Scan(const fs::path& folder) const {
        if (!fs::is_directory(folder))
            throw std::runtime_error("Вказана папка не існує: " + folder.string());

        std::vector<fs::path> result;
        for (const auto& entry : fs::directory_iterator(folder)) {
            if (entry.is_regular_file() && IsProjectFile(entry.path()))
                result.push_back(entry.path());
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    bool ProjectScanner::IsProjectFile(const fs::path& path) {
        std::wstring ext = path.extension().wstring();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);
        return ext == L".cpp" || ext == L".h" || ext == L".rc";
    }
}