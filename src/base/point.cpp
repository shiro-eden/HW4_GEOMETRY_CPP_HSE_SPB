#include "point.hpp"

#include <cmath>

#include "utils.hpp"


Point::Point(double x, double y) : x(x), y(y) {}


bool operator==(const Point& lhs, const Point& rhs) {
    return detail::IsEqual(lhs.x, rhs.x) and detail::IsEqual(lhs.y, rhs.y);
}

bool operator!=(const Point& lhs, const Point& rhs) {
    return not(lhs == rhs);
}


double Distance(const Point& first, const Point& second) {
    return std::hypot(second.x - first.x, second.y - first.y);
}

Point Midpoint(const Point& first, const Point& second) {
    return Point(
        (first.x + second.x) / 2.0,
        (first.y + second.y) / 2.0
    );
}


Point RotatePoint(const Point& point, const Point& center, double angle_deg) {
    double shift_to_center_x = point.x - center.x;
    double shift_to_center_y = point.y - center.y;
    double angle_radians = detail::DegreesToRadians(angle_deg);
    double cos_angle = std::cos(angle_radians);
    double sin_angle = std::sin(angle_radians);

    return Point(
        center.x + shift_to_center_x * cos_angle - shift_to_center_y * sin_angle,
        center.y + shift_to_center_x * sin_angle + shift_to_center_y * cos_angle
    );
}

Point ReflectPoint(const Point& point, const Point& center) {
    return Point(
        2.0 * center.x - point.x,
        2.0 * center.y - point.y
    );
}

Point ScalePoint(const Point& point, const Point& center, double coefficient) {
    double shift_to_center_x = point.x - center.x;
    double shift_to_center_y = point.y - center.y;

    return Point(
        center.x + shift_to_center_x * coefficient,
        center.y + shift_to_center_y * coefficient
    );
}
