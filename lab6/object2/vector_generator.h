#pragma once

#include <random>
#include <vector>

class VectorGenerator {
    public:
        VectorGenerator();

        std::vector<double> generate(int count, double minValue, double maxValue);

    private:
        std::mt19937 engine_;
};