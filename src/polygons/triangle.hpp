#pragma once

#include <tuple>

#include "../base/line.hpp"
#include "../ellipses/circle.hpp"
#include "polygon.hpp"

class Triangle : public Polygon {
public:
    Triangle(const Point& first, const Point& second, const Point& third);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
    Point Centroid() const;
    Point Orthocenter() const;
    Line EulerLine() const;
    Circle NinePointsCircle() const;
    Point Incenter() const;
    Point Circumcenter() const;
    std::tuple<double, double, double> SidesOfTriangle() const;
};
