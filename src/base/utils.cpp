#include "utils.hpp"

#include <cmath>
#include <numbers>

namespace detail {

bool IsEqual(double lhs, double rhs, double eps) {
    return std::fabs(rhs - lhs) < eps;
}

bool IsZero(double value, double eps) {
    return std::fabs(value) < eps;
}

bool IsLess(double lhs, double rhs, double eps) {
    return not IsEqual(lhs, rhs, eps) and (lhs < rhs);
}

bool IsLessOrEqual(double lhs, double rhs, double eps) {
    return IsEqual(lhs, rhs, eps) or (lhs < rhs);
}

double DegreesToRadians(double degrees) {
    return degrees * (std::numbers::pi / 180.0);
}

}  // namespace detail
