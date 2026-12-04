#include <iostream>
#include <vector>
#include "shapes.h"
#include "utils.h"

int main() {
    Circle circle(2.0);
    std::cout << Describe(circle) << std::endl;
    return 0;
}