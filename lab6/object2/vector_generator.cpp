#include "vector_generator.h"

#include <algorithm>

VectorGenerator::VectorGenerator() : engine_(std::random_device{}()) {}

std::vector<double> VectorGenerator::generate(int count, double minValue, double maxValue) {
    std::vector<double> values;

    if (count <= 0) {
        return values;
    }

    if (minValue > maxValue) {
        std::swap(minValue, maxValue);
    }

    values.reserve(static_cast<size_t>(count));

    if (minValue == maxValue) {
        values.assign(static_cast<size_t>(count), minValue);
        return values;
    }

    std::uniform_real_distribution<double> distribution(minValue, maxValue);

    for (int index = 0; index < count; ++index) {
        values.push_back(distribution(engine_));
    }

    return values;
}