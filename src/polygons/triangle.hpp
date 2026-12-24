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

inline Triangle::Triangle(const Point& first, const Point& second, const Point& third)
    : Polygon({first, second, third}) {}

inline Circle Triangle::CircumscribedCircle() const {
    Point circum_center = Circumcenter();

    return Circle(
        circum_center,
        Distance(vertices_[0], circum_center)
    );
}

inline Circle Triangle::InscribedCircle() const {
    Point incenter = Incenter();

    return Circle(
        incenter,
        Distance(Line(vertices_[0], vertices_[1]), incenter)
    );
}

inline Circle Triangle::NinePointsCircle() const {
    auto [a, b, c] = SidesOfTriangle();

    return Circle(
        Midpoint(Circumcenter(), Orthocenter()),
        a * b * c / 8.0 / Area()
    );
}

inline Point Triangle::Centroid() const {
    auto [x1, y1] = vertices_[0];
    auto [x2, y2] = vertices_[1];
    auto [x3, y3] = vertices_[2];

    return Point(
        (x1 + x2 + x3) / 3.0,
        (y1 + y2 + y3) / 3.0
    );
}

inline Point Triangle::Orthocenter() const {
    auto [x1, y1] = vertices_[0];
    auto [x2, y2] = vertices_[1];
    auto [x3, y3] = vertices_[2];
    Point circumcenter = Circumcenter();

    return Point(
        x1 + x2 + x3 - 2.0 * circumcenter.x,
        y1 + y2 + y3 - 2.0 * circumcenter.y
    );
}

inline Line Triangle::EulerLine() const {
    return Line(Orthocenter(), Circumcenter());
}

inline Point Triangle::Incenter() const {
    auto [x1, y1] = vertices_[0];
    auto [x2, y2] = vertices_[1];
    auto [x3, y3] = vertices_[2];
    auto [a, b, c] = SidesOfTriangle();

    double x0 = (a * x1 + b * x2 + c * x3) / (a + b + c);
    double y0 = (a * y1 + b * y2 + c * y3) / (a + b + c);

    return Point(x0, y0);
}

inline Point Triangle::Circumcenter() const {
    auto [x1, y1] = vertices_[0];
    auto [x2, y2] = vertices_[1];
    auto [x3, y3] = vertices_[2];

    double ax = x2 - x1;
    double ay = y2 - y1;
    double bx = x3 - x1;
    double by = y3 - y1;
    double denom = 2.0 * (ax * by - ay * bx);

    double a_sq = ax * ax + ay * ay;
    double b_sq = bx * bx + by * by;
    double ux = (by * a_sq - ay * b_sq) / denom;
    double uy = (ax * b_sq - bx * a_sq) / denom;

    return Point(x1 + ux, y1 + uy);
}

inline std::tuple<double, double, double> Triangle::SidesOfTriangle() const {
    double a = Distance(vertices_[1], vertices_[2]);
    double b = Distance(vertices_[0], vertices_[2]);
    double c = Distance(vertices_[0], vertices_[1]);
    return {a, b, c};
}
