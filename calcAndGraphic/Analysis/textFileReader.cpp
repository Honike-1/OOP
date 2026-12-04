#include "TextFileReader.h"
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace Analysis {
    std::string TextFileReader::ReadAll(const std::filesystem::path& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file)
            throw std::runtime_error("Не вдалося відкрити файл: " + path.string());

        return std::string(std::istreambuf_iterator<char>(file),
                           std::istreambuf_iterator<char>());
    }
}