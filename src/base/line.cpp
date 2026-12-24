#include "line.hpp"

#include <cmath>
#include <stdexcept>

#include "utils.hpp"


Line::Line(const Point& first, const Point& second) {
    if (first == second) {
        throw std::invalid_argument("Points are equal");
    }
    a_ = first.y - second.y;
    b_ = second.x - first.x;
    c_ = -(a_ * first.x + b_ * first.y);
    Normalize();
}

Line::Line(double slope, double shift) : Line(slope, -1.0, shift) {}

Line::Line(const Point& point, double slope)
    : Line(slope, -1.0, point.y - slope * point.x) {}

Line::Line(double a, double b, double c) : a_(a), b_(b), c_(c) {
    if (detail::IsZero(a_) and detail::IsZero(b_)) {
        throw std::invalid_argument("Line coefficients a and b cannot both be zero");
    }
    Normalize();
}


Line Line::FromPointAndNormal(const Point& point, const Vector& normal) {
    return Line(
        normal.x,
        normal.y,
        -(normal.x * point.x + normal.y * point.y)
    );
}

Line Line::FromPointAndDirection(const Point& point, const Vector& direction) {
    return FromPointAndNormal(point, direction.Perpendicular());
}

Line Line::PerpendicularBisector(const Point& first, const Point& second) {
    if (first == second) {
        throw std::invalid_argument("Points are equal");
    }
    return FromPointAndNormal(Midpoint(first, second), second - first);
}


double Line::A() const {
    return a_;
}

double Line::B() const {
    return b_;
}

double Line::C() const {
    return c_;
}

Vector Line::Normal() const {
    return Vector(a_, b_);
}

Vector Line::Direction() const {
    return Vector(-b_, a_);
}


Point Line::Project(const Point& point) const {
    double signed_dist = a_ * point.x + b_ * point.y + c_;
    return point - Normal() * signed_dist;
}

Point Line::Reflect(const Point& point) const {
    double signed_dist = a_ * point.x + b_ * point.y + c_;
    return point - Normal() * (2.0 * signed_dist);
}

Point Line::Intersect(const Line& other) const {
    double det = a_ * other.b_ - other.a_ * b_;
    if (detail::IsZero(det)) {
        throw std::invalid_argument("Lines are parallel");
    }
    double x = (b_ * other.c_ - other.b_ * c_) / det;
    double y = (c_ * other.a_ - other.c_ * a_) / det;
    return Point(x, y);
}


bool Line::IsParallelTo(const Line& other) const {
    return detail::IsZero(a_ * other.b_ - other.a_ * b_);
}

bool Line::ContainsPoint(const Point& point) const {
    return detail::IsZero(a_ * point.x + b_ * point.y + c_);
}


bool Line::operator==(const Line& other) const {
    bool same = detail::IsEqual(a_, other.a_) and
                detail::IsEqual(b_, other.b_) and
                detail::IsEqual(c_, other.c_);
    bool opposite = detail::IsEqual(a_, -other.a_) and
                    detail::IsEqual(b_, -other.b_) and
                    detail::IsEqual(c_, -other.c_);
    return same or opposite;
}

bool Line::operator!=(const Line& other) const {
    return not(*this == other);
}


void Line::Normalize() {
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


double Distance(const Point& point, const Line& line) {
    return std::fabs(line.A() * point.x + line.B() * point.y + line.C());
}

double Distance(const Line& line, const Point& point) {
    return Distance(point, line);
}

Point ReflectPoint(const Point& point, const Line& axis) {
    return axis.Reflect(point);
}
