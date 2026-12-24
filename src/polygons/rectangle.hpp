#pragma once

#include <cmath>
#include <utility>
#include <vector>

#include "../base/vector.hpp"
#include "polygon.hpp"

class Rectangle : public Polygon {
public:
    Rectangle(const Point& first, const Point& second, double ratio);

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;

protected:
    static std::vector<Point> BuildVertices(const Point& first, const Point& second, double ratio);
};

inline Rectangle::Rectangle(const Point& first, const Point& second, double ratio)
    : Polygon(BuildVertices(first, second, ratio)) {}

inline Point Rectangle::Center() const {
    return Midpoint(vertices_[0], vertices_[2]);
}

inline std::pair<Line, Line> Rectangle::Diagonals() const {
    return std::pair(
        Line(vertices_[0], vertices_[2]),
        Line(vertices_[1], vertices_[3])
    );
}

inline std::vector<Point> Rectangle::BuildVertices(const Point& first, const Point& second, double ratio) {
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
