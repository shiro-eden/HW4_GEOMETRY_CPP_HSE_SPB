#pragma once

#include "ellipse.hpp"

class Circle : public Ellipse {
public:
    Circle(const Point& center, double radius);

    double Radius() const;

    double Perimeter() const override;
    double Area() const override;
};
