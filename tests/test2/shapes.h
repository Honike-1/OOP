#pragma once
#include <string>
#include "base.h"

class Circle : public Shape {
public:
    explicit Circle(double radius);
    std::string Name() const override;

private:
    double m_radius;
};