#include "rectangle.hpp"

#include <cmath>

#include "../base/vector.hpp"


Rectangle::Rectangle(const Point& first, const Point& second, double ratio)
    : Polygon(BuildVertices(first, second, ratio)) {}


Point Rectangle::Center() const {
    return Midpoint(vertices_[0], vertices_[2]);
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    return std::pair(
        Line(vertices_[0], vertices_[2]),
        Line(vertices_[1], vertices_[3])
    );
}


std::vector<Point> Rectangle::BuildVertices(const Point& first, const Point& second, double ratio) {
    double r = std::fabs(ratio);
    if (r > 1.0) {
        r = 1.0 / r;
    }

    Vector diag = second - first;
    double denom = 1.0 + r * r;
    Vector short_side = diag * (r * r / denom) + diag.Perpendicular() * (r / denom);

    Point left_vertex = first + short_side;
    Point right_vertex = second - short_side;
    return {first, right_vertex, second, left_vertex};
}
