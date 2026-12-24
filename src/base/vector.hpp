#pragma once

#include <cmath>
#include <stdexcept>

#include "point.hpp"
#include "utils.hpp"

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

inline Vector::Vector(double x, double y) : x(x), y(y) {}

inline Vector::Vector(const Point& from, const Point& to)
    : x(to.x - from.x), y(to.y - from.y) {}

inline Vector::Vector(const Point& point) : x(point.x), y(point.y) {}

inline double Vector::Length() const {
    return std::hypot(x, y);
}

inline double Vector::LengthSquared() const {
    return x * x + y * y;
}

inline Vector Vector::Normalized() const {
    double len = Length();
    if (detail::IsZero(len)) {
        throw std::invalid_argument("Cannot normalize zero vector");
    }
    return Vector(x / len, y / len);
}

inline Vector Vector::Perpendicular() const {
    return Vector(-y, x);
}

inline Vector Vector::Rotated(double angle_rad) const {
    double cos_angle = std::cos(angle_rad);
    double sin_angle = std::sin(angle_rad);

    return Vector(
        x * cos_angle - y * sin_angle,
        x * sin_angle + y * cos_angle
    );
}

inline Vector& Vector::operator+=(const Vector& other) {
    x += other.x;
    y += other.y;
    return *this;
}

inline Vector& Vector::operator-=(const Vector& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

inline Vector& Vector::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

inline Vector& Vector::operator/=(double scalar) {
    if (scalar == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    x /= scalar;
    y /= scalar;
    return *this;
}

inline Vector Vector::operator-() const {
    return Vector(-x, -y);
}

inline Vector operator+(const Vector& lhs, const Vector& rhs) {
    Vector result = lhs;
    result += rhs;
    return result;
}

inline Vector operator-(const Vector& lhs, const Vector& rhs) {
    Vector result = lhs;
    result -= rhs;
    return result;
}

inline Vector operator*(const Vector& vec, double scalar) {
    Vector result = vec;
    result *= scalar;
    return result;
}

inline Vector operator*(double scalar, const Vector& vec) {
    return vec * scalar;
}

inline Vector operator/(const Vector& vec, double scalar) {
    Vector result = vec;
    result /= scalar;
    return result;
}

inline bool operator==(const Vector& lhs, const Vector& rhs) {
    return detail::IsEqual(lhs.x, rhs.x) and detail::IsEqual(lhs.y, rhs.y);
}

inline bool operator!=(const Vector& lhs, const Vector& rhs) {
    return not(lhs == rhs);
}

inline double Dot(const Vector& lhs, const Vector& rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

inline double Cross(const Vector& lhs, const Vector& rhs) {
    return lhs.x * rhs.y - lhs.y * rhs.x;
}

inline Vector operator-(const Point& to, const Point& from) {
    return Vector(from, to);
}

inline Point operator+(const Point& point, const Vector& shift) {
    return Point(point.x + shift.x, point.y + shift.y);
}

inline Point operator-(const Point& point, const Vector& shift) {
    return Point(point.x - shift.x, point.y - shift.y);
}
