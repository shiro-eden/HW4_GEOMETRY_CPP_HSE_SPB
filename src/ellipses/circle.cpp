#include "circle.hpp"

#include <numbers>


Circle::Circle(const Point& center, double radius) : Ellipse(center, center, 2.0 * radius) {}


double Circle::Radius() const {
    return dist_sum_ / 2.0;
}

double Circle::Perimeter() const {
    return std::numbers::pi * dist_sum_;
}

double Circle::Area() const {
    return std::numbers::pi * Radius() * Radius();
}
