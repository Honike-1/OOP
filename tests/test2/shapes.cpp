#include "shapes.h"

Circle::Circle(double radius)
    : m_radius(radius) {
}

std::string Circle::Name() const {
    return "circle";
}