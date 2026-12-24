#pragma once

#include <cmath>
#include <stdexcept>

#include "point.hpp"
#include "utils.hpp"
#include "vector.hpp"

// Прямая в общем виде: a_ * x + b_ * y + c_ = 0
class Line {
public:
    Line(const Point& first, const Point& second);
    Line(double slope, double shift);
    Line(const Point& point, double slope);
    Line(double a, double b, double c);

    static Line FromPointAndNormal(const Point& point, const Vector& normal);
    static Line FromPointAndDirection(const Point& point, const Vector& direction);
    static Line PerpendicularBisector(const Point& first, const Point& second);

    double A() const;
    double B() const;
    double C() const;

    Vector Normal() const;
    Vector Direction() const;

    Point Project(const Point& point) const;
    Point Reflect(const Point& point) const;
    Point Intersect(const Line& other) const;

    bool IsParallelTo(const Line& other) const;
    bool ContainsPoint(const Point& point) const;

    bool operator==(const Line& other) const;
    bool operator!=(const Line& other) const;

private:
    void Normalize();

    double a_ = 0.0;
    double b_ = 0.0;
    double c_ = 0.0;
};

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
Point ReflectPoint(const Point& point, const Line& axis);

inline Line::Line(const Point& first, const Point& second) {
    if (first == second) {
        throw std::invalid_argument("Points are equal");
    }
    a_ = first.y - second.y;
    b_ = second.x - first.x;
    c_ = -(a_ * first.x + b_ * first.y);
    Normalize();
}

inline Line::Line(double slope, double shift) : Line(slope, -1.0, shift) {}

inline Line::Line(const Point& point, double slope)
    : Line(slope, -1.0, point.y - slope * point.x) {}

inline Line::Line(double a, double b, double c) : a_(a), b_(b), c_(c) {
    if (detail::IsZero(a_) and detail::IsZero(b_)) {
        throw std::invalid_argument("Line coefficients a and b cannot both be zero");
    }
    Normalize();
}

inline Line Line::FromPointAndNormal(const Point& point, const Vector& normal) {
    return Line(
        normal.x,
        normal.y,
        -(normal.x * point.x + normal.y * point.y)
    );
}

inline Line Line::FromPointAndDirection(const Point& point, const Vector& direction) {
    return FromPointAndNormal(point, direction.Perpendicular());
}

inline Line Line::PerpendicularBisector(const Point& first, const Point& second) {
    if (first == second) {
        throw std::invalid_argument("Points are equal");
    }
    return FromPointAndNormal(Midpoint(first, second), second - first);
}

inline double Line::A() const {
    return a_;
}

inline double Line::B() const {
    return b_;
}

inline double Line::C() const {
    return c_;
}

inline Vector Line::Normal() const {
    return Vector(a_, b_);
}

inline Vector Line::Direction() const {
    return Vector(-b_, a_);
}

inline Point Line::Project(const Point& point) const {
    double signed_dist = a_ * point.x + b_ * point.y + c_;
    return point - Normal() * signed_dist;
}

inline Point Line::Reflect(const Point& point) const {
    double signed_dist = a_ * point.x + b_ * point.y + c_;
    return point - Normal() * (2.0 * signed_dist);
}

inline Point Line::Intersect(const Line& other) const {
    double det = a_ * other.b_ - other.a_ * b_;
    if (detail::IsZero(det)) {
        throw std::invalid_argument("Lines are parallel");
    }
    double x = (b_ * other.c_ - other.b_ * c_) / det;
    double y = (c_ * other.a_ - other.c_ * a_) / det;
    return Point(x, y);
}

inline bool Line::IsParallelTo(const Line& other) const {
    return detail::IsZero(a_ * other.b_ - other.a_ * b_);
}

inline bool Line::ContainsPoint(const Point& point) const {
    return detail::IsZero(a_ * point.x + b_ * point.y + c_);
}

inline bool Line::operator==(const Line& other) const {
    bool same = detail::IsEqual(a_, other.a_) and
                detail::IsEqual(b_, other.b_) and
                detail::IsEqual(c_, other.c_);
    bool opposite = detail::IsEqual(a_, -other.a_) and
                    detail::IsEqual(b_, -other.b_) and
                    detail::IsEqual(c_, -other.c_);
    return same or opposite;
}

inline bool Line::operator!=(const Line& other) const {
    return not(*this == other);
}

inline void Line::Normalize() {
    double norm = std::hypot(a_, b_);
    a_ /= norm;
    b_ /= norm;
    c_ /= norm;
    if (a_ < -detail::kEps or (detail::IsZero(a_) and b_ < 0.0)) {
        a_ = -a_;
        b_ = -b_;
        c_ = -c_;
    }
}

inline double Distance(const Point& point, const Line& line) {
    return std::fabs(line.A() * point.x + line.B() * point.y + line.C());
}

inline double Distance(const Line& line, const Point& point) {
    return Distance(point, line);
}

inline Point ReflectPoint(const Point& point, const Line& axis) {
    return axis.Reflect(point);
}
