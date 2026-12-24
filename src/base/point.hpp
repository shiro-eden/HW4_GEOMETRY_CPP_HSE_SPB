#pragma once

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x, double y);
};

bool operator==(const Point& lhs, const Point& rhs);
bool operator!=(const Point& lhs, const Point& rhs);

double Distance(const Point& first, const Point& second);
Point Midpoint(const Point& first, const Point& second);

Point RotatePoint(const Point& point, const Point& center, double angle_deg);
Point ReflectPoint(const Point& point, const Point& center);
Point ScalePoint(const Point& point, const Point& center, double coefficient);
