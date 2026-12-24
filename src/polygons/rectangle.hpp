#pragma once

#include <utility>
#include <vector>

#include "polygon.hpp"

class Rectangle : public Polygon {
public:
    Rectangle(const Point& first, const Point& second, double ratio);

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;

protected:
    static std::vector<Point> BuildVertices(const Point& first, const Point& second, double ratio);
};
