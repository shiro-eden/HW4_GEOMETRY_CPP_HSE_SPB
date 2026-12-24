#pragma once

#include "point.hpp"

struct Vector {
    double x = 0.0;
    double y = 0.0;

    Vector() = default;
    Vector(double x, double y);
    Vector(const Point& from, const Point& to);
    explicit Vector(const Point& point);

    double Length() const;
    double LengthSquared() const;
    Vector Normalized() const;
    Vector Perpendicular() const;
    Vector Rotated(double angle_rad) const;

    Vector& operator+=(const Vector& other);
    Vector& operator-=(const Vector& other);
    Vector& operator*=(double scalar);
    Vector& operator/=(double scalar);
    Vector operator-() const;
};

Vector operator+(const Vector& lhs, const Vector& rhs);
Vector operator-(const Vector& lhs, const Vector& rhs);
Vector operator*(const Vector& vec, double scalar);
Vector operator*(double scalar, const Vector& vec);
Vector operator/(const Vector& vec, double scalar);

bool operator==(const Vector& lhs, const Vector& rhs);
bool operator!=(const Vector& lhs, const Vector& rhs);

double Dot(const Vector& lhs, const Vector& rhs);
double Cross(const Vector& lhs, const Vector& rhs);

Vector operator-(const Point& to, const Point& from);
Point operator+(const Point& point, const Vector& shift);
Point operator-(const Point& point, const Vector& shift);
