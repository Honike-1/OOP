#pragma once

#include <string>
#include <vector>

class VectorSerializer {
    public:
        static std::wstring toText(const std::vector<double>& values);
        static std::vector<double> fromText(const std::wstring& text);

    private:
        VectorSerializer() = delete;
};