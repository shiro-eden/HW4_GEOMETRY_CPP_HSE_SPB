#include "ellipse.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <utility>

#include "../base/utils.hpp"
#include "../base/vector.hpp"


Ellipse::Ellipse(const Point& focus1, const Point& focus2, double dist_sum)
    : focus1_(focus1), focus2_(focus2), dist_sum_(dist_sum) {}


std::pair<Point, Point> Ellipse::Focuses() const {
    return std::pair(focus1_, focus2_);
}

std::pair<Line, Line> Ellipse::Directrices() const {
    double c = FocalDistance();
    if (detail::IsZero(c)) {
        throw std::invalid_argument("Circle has no directrices");
    }
    double a = SemiMajorAxis();
    double dist = a * a / c;
    Point center = Center();
    Vector axis = (focus2_ - focus1_).Normalized();

    return std::pair(
        Line::FromPointAndNormal(center - axis * dist, axis),
        Line::FromPointAndNormal(center + axis * dist, axis)
    );
}

double Ellipse::Eccentricity() const {
    if (detail::IsZero(dist_sum_)) {
        return 0.0;
    }
    return Distance(focus1_, focus2_) / dist_sum_;
}

Point Ellipse::Center() const {
    return Midpoint(focus1_, focus2_);
}


double Ellipse::Perimeter() const {
    double eccentricity = std::clamp(Eccentricity(), 0.0, 1.0);
    return 2.0 * dist_sum_ * std::comp_ellint_2(eccentricity);
}

double Ellipse::Area() const {
    return std::numbers::pi * SemiMajorAxis() * SemiMinorAxis();
}


bool Ellipse::operator==(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }

    bool same_focuses =
        (focus1_ == other->focus1_ and focus2_ == other->focus2_) or
        (focus1_ == other->focus2_ and focus2_ == other->focus1_);
    return same_focuses and detail::IsEqual(dist_sum_, other->dist_sum_);
}

bool Ellipse::IsCongruentTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }
    return detail::IsEqual(dist_sum_, other->dist_sum_) and
           detail::IsEqual(FocalDistance(), other->FocalDistance());
}

bool Ellipse::IsSimilarTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }
    return detail::IsEqual(Eccentricity(), other->Eccentricity());
}

bool Ellipse::ContainsPoint(const Point& point) const {
    double sum = Distance(point, focus1_) + Distance(point, focus2_);
    return detail::IsLessOrEqual(sum, dist_sum_);
}


void Ellipse::Rotate(const Point& center, double angle_deg) {
    focus1_ = RotatePoint(focus1_, center, angle_deg);
    focus2_ = RotatePoint(focus2_, center, angle_deg);
}

void Ellipse::Reflect(const Point& center) {
    focus1_ = ReflectPoint(focus1_, center);
    focus2_ = ReflectPoint(focus2_, center);
}

void Ellipse::Reflect(const Line& axis) {
    focus1_ = ReflectPoint(focus1_, axis);
    focus2_ = ReflectPoint(focus2_, axis);
}

void Ellipse::Scale(const Point& center, double coefficient) {
    focus1_ = ScalePoint(focus1_, center, coefficient);
    focus2_ = ScalePoint(focus2_, center, coefficient);
    dist_sum_ *= std::fabs(coefficient);
}


double Ellipse::SemiMajorAxis() const {
    return dist_sum_ / 2.0;
}

double Ellipse::SemiMinorAxis() const {
    double a = SemiMajorAxis();
    double c = FocalDistance();
    double b_sq = a * a - c * c;
    return b_sq > 0.0 ? std::sqrt(b_sq) : 0.0;
}

double Ellipse::FocalDistance() const {
    return Distance(focus1_, focus2_) / 2.0;
}
