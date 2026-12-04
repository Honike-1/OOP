#pragma once

#include <filesystem>
#include <string>

namespace Analysis {
    class TextFileReader {
        public:
            static std::string ReadAll(const std::filesystem::path& path);
    };
}