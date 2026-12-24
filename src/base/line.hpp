#pragma once

#include "point.hpp"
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
