#include "vector_sorter.h"

#include <algorithm>

std::vector<double> VectorSorter::sorted(const std::vector<double>& values) {
    std::vector<double> result(values);
    std::sort(result.begin(), result.end());
    return result;
}