#include "IncludeParser.h"
#include <sstream>

namespace Analysis {
    std::vector<IncludeDirective> IncludeParser::Parse(const std::string& text) const {
        std::vector<IncludeDirective> result;
        std::istringstream input(text);
        std::string line;
        bool inBlockComment = false;

        while (std::getline(input, line)) {
            const std::string clean = StripComments(line, inBlockComment);
            IncludeDirective directive("", false);
            if (TryParseDirective(clean, directive))
                result.push_back(std::move(directive));
        }
        return result;
    }

    std::string IncludeParser::StripComments(const std::string& line, bool& inBlockComment) {
        std::string out;
        for (size_t i = 0; i < line.size(); ++i) {
            if (inBlockComment) {
                if (line[i] == '*' && i + 1 < line.size() && line[i + 1] == '/') {
                    inBlockComment = false;
                    ++i;
                }
                continue;
            }
            if (line[i] == '/' && i + 1 < line.size()) {
                if (line[i + 1] == '/')
                    break;
                if (line[i + 1] == '*') {
                    inBlockComment = true;
                    ++i;
                    continue;
                }
            }
            out.push_back(line[i]);
        }
        return out;
    }

    size_t IncludeParser::SkipSpaces(const std::string& s, size_t pos) {
        while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\r'))
            ++pos;
        return pos;
    }

    bool IncludeParser::TryParseDirective(const std::string& line, IncludeDirective& result) {
        size_t pos = SkipSpaces(line, 0);
        if (pos >= line.size() || line[pos] != '#')
            return false;

        pos = SkipSpaces(line, pos + 1);
        static const std::string keyword = "include";
        if (line.compare(pos, keyword.size(), keyword) != 0)
            return false;

        pos = SkipSpaces(line, pos + keyword.size());
        if (pos >= line.size())
            return false;

        char closing;
        bool isSystem;
        if (line[pos] == '"')      { closing = '"'; isSystem = false; }
        else if (line[pos] == '<') { closing = '>'; isSystem = true;  }
        else
            return false;

        const size_t end = line.find(closing, pos + 1);
        if (end == std::string::npos)
            return false;

        result = IncludeDirective(line.substr(pos + 1, end - pos - 1), isSystem);
        return true;
    }
}