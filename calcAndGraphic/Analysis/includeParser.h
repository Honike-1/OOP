#pragma once

#include <string>
#include <vector>
#include "IncludeDirective.h"

namespace Analysis {
    class IncludeParser {
    public:
        std::vector<IncludeDirective> Parse(const std::string& text) const;

    private:
        static std::string StripComments(const std::string& line, bool& inBlockComment);
        static bool TryParseDirective(const std::string& line, IncludeDirective& result);
        static size_t SkipSpaces(const std::string& s, size_t pos);
    };
}