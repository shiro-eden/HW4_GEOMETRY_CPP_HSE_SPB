#pragma once

namespace detail {

inline constexpr double kEps = 1e-6;

bool IsEqual(double lhs, double rhs, double eps = kEps);
bool IsZero(double value, double eps = kEps);
bool IsLess(double lhs, double rhs, double eps = kEps);
bool IsLessOrEqual(double lhs, double rhs, double eps = kEps);
double DegreesToRadians(double degrees);

}  // namespace detail
