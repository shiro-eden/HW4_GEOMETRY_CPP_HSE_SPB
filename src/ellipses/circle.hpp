#pragma once

#include <numbers>

#include "ellipse.hpp"

class Circle : public Ellipse {
public:
    Circle(const Point& center, double radius);

    double Radius() const;

    double Perimeter() const override;
    double Area() const override;
};

inline Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2.0 * radius) {}

inline double Circle::Radius() const {
    return dist_sum_ / 2.0;
}

inline double Circle::Perimeter() const {
    return std::numbers::pi * dist_sum_;
}

inline double Circle::Area() const {
    return std::numbers::pi * Radius() * Radius();
}
