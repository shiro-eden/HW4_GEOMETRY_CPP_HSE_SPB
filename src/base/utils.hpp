#pragma once

#include <cmath>
#include <numbers>

namespace detail {

inline constexpr double kEps = 1e-6;

bool IsEqual(double lhs, double rhs, double eps = kEps);
bool IsZero(double value, double eps = kEps);
bool IsLess(double lhs, double rhs, double eps = kEps);
bool IsLessOrEqual(double lhs, double rhs, double eps = kEps);
double DegreesToRadians(double degrees);

inline bool IsEqual(double lhs, double rhs, double eps) {
    return std::fabs(rhs - lhs) < eps;
}

inline bool IsZero(double value, double eps) {
    return std::fabs(value) < eps;
}

inline bool IsLess(double lhs, double rhs, double eps) {
    return not IsEqual(lhs, rhs, eps) and (lhs < rhs);
}

inline bool IsLessOrEqual(double lhs, double rhs, double eps) {
    return IsEqual(lhs, rhs, eps) or (lhs < rhs);
}

inline double DegreesToRadians(double degrees) {
    return degrees * (std::numbers::pi / 180.0);
}

}  // namespace detail
