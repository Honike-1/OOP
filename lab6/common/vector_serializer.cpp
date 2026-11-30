#include "vector_serializer.h"
#include <iomanip>
#include <locale>
#include <sstream>

std::wstring VectorSerializer::toText(const std::vector<double>& values) {
    std::wostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(6);

    for (double value : values) {
        stream << value << L"\r\n";
    }

    return stream.str();
}

std::vector<double> VectorSerializer::fromText(const std::wstring& text) {
    std::wistringstream stream(text);
    stream.imbue(std::locale::classic());

    std::vector<double> values;
    double value = 0.0;

    while (stream >> value) {
        values.push_back(value);
    }

    return values;
}