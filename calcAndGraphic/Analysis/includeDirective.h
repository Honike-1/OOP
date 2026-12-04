#pragma once

#include <string>

namespace Analysis {
    class IncludeDirective {
    public:
        IncludeDirective(std::string name, bool isSystem)
            : m_name(std::move(name)), m_isSystem(isSystem) {}

        const std::string& Name() const { return m_name; }
        bool IsSystem() const { return m_isSystem; }

    private:
        std::string m_name;
        bool m_isSystem;
    };
}