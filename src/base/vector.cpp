#include "vector.hpp"

#include <cmath>
#include <stdexcept>

#include "utils.hpp"


Vector::Vector(double x, double y) : x(x), y(y) {}

Vector::Vector(const Point& from, const Point& to)
    : x(to.x - from.x), y(to.y - from.y) {}

Vector::Vector(const Point& point) : x(point.x), y(point.y) {}


double Vector::Length() const {
    return std::hypot(x, y);
}

double Vector::LengthSquared() const {
    return x * x + y * y;
}

Vector Vector::Normalized() const {
    double len = Length();
    if (detail::IsZero(len)) {
        throw std::invalid_argument("Cannot normalize zero vector");
    }
    return Vector(x / len, y / len);
}

Vector Vector::Perpendicular() const {
    return Vector(-y, x);
}

Vector Vector::Rotated(double angle_rad) const {
    double cos_angle = std::cos(angle_rad);
    double sin_angle = std::sin(angle_rad);

    return Vector(
        x * cos_angle - y * sin_angle,
        x * sin_angle + y * cos_angle
    );
}


Vector& Vector::operator+=(const Vector& other) {
    x += other.x;
    y += other.y;
    return *this;
}

Vector& Vector::operator-=(const Vector& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

Vector& Vector::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

Vector& Vector::operator/=(double scalar) {
    if (scalar == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    x /= scalar;
    y /= scalar;
    return *this;
}

Vector Vector::operator-() const {
    return Vector(-x, -y);
}


Vector operator+(const Vector& lhs, const Vector& rhs) {
    Vector result = lhs;
    result += rhs;
    return result;
}

Vector operator-(const Vector& lhs, const Vector& rhs) {
    Vector result = lhs;
    result -= rhs;
    return result;
}

Vector operator*(const Vector& vec, double scalar) {
    Vector result = vec;
    result *= scalar;
    return result;
}

Vector operator*(double scalar, const Vector& vec) {
    return vec * scalar;
}

Vector operator/(const Vector& vec, double scalar) {
    Vector result = vec;
    result /= scalar;
    return result;
}


bool operator==(const Vector& lhs, const Vector& rhs) {
    return detail::IsEqual(lhs.x, rhs.x) and detail::IsEqual(lhs.y, rhs.y);
}

bool operator!=(const Vector& lhs, const Vector& rhs) {
    return not(lhs == rhs);
}


double Dot(const Vector& lhs, const Vector& rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

double Cross(const Vector& lhs, const Vector& rhs) {
    return lhs.x * rhs.y - lhs.y * rhs.x;
}


Vector operator-(const Point& to, const Point& from) {
    return Vector(from, to);
}

Point operator+(const Point& point, const Vector& shift) {
    return Point(point.x + shift.x, point.y + shift.y);
}

Point operator-(const Point& point, const Vector& shift) {
    return Point(point.x - shift.x, point.y - shift.y);
}
