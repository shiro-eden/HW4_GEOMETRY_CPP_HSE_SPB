#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <utility>

#include "../base/shape.hpp"
#include "../base/utils.hpp"
#include "../base/vector.hpp"

class Ellipse : public Shape {
public:
    Ellipse(const Point& focus1, const Point& focus2, double dist_sum);

    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;

    double Perimeter() const override;
    double Area() const override;

    bool operator==(const Shape& another) const override;
    bool IsCongruentTo(const Shape& another) const override;
    bool IsSimilarTo(const Shape& another) const override;
    bool ContainsPoint(const Point& point) const override;

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;

protected:
    double SemiMajorAxis() const;
    double SemiMinorAxis() const;
    double FocalDistance() const;

    Point focus1_;
    Point focus2_;
    double dist_sum_ = 0.0;
};

inline Ellipse::Ellipse(const Point& focus1, const Point& focus2, double dist_sum)
    : focus1_(focus1), focus2_(focus2), dist_sum_(dist_sum) {}

inline std::pair<Point, Point> Ellipse::Focuses() const {
    return std::pair(focus1_, focus2_);
}

inline std::pair<Line, Line> Ellipse::Directrices() const {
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

inline double Ellipse::Eccentricity() const {
    if (detail::IsZero(dist_sum_)) {
        return 0.0;
    }
    return Distance(focus1_, focus2_) / dist_sum_;
}

inline Point Ellipse::Center() const {
    return Midpoint(focus1_, focus2_);
}

inline double Ellipse::Perimeter() const {
    double eccentricity = std::clamp(Eccentricity(), 0.0, 1.0);
    return 2.0 * dist_sum_ * std::comp_ellint_2(eccentricity);
}

inline double Ellipse::Area() const {
    return std::numbers::pi * SemiMajorAxis() * SemiMinorAxis();
}

inline bool Ellipse::operator==(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }

    bool same_focuses =
        (focus1_ == other->focus1_ and focus2_ == other->focus2_) or
        (focus1_ == other->focus2_ and focus2_ == other->focus1_);
    return same_focuses and detail::IsEqual(dist_sum_, other->dist_sum_);
}

inline bool Ellipse::IsCongruentTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }
    return detail::IsEqual(dist_sum_, other->dist_sum_) and
           detail::IsEqual(FocalDistance(), other->FocalDistance());
}

inline bool Ellipse::IsSimilarTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Ellipse*>(&another);
    if (other == nullptr) {
        return false;
    }
    return detail::IsEqual(Eccentricity(), other->Eccentricity());
}

inline bool Ellipse::ContainsPoint(const Point& point) const {
    double sum = Distance(point, focus1_) + Distance(point, focus2_);
    return detail::IsLessOrEqual(sum, dist_sum_);
}

inline void Ellipse::Rotate(const Point& center, double angle_deg) {
    focus1_ = RotatePoint(focus1_, center, angle_deg);
    focus2_ = RotatePoint(focus2_, center, angle_deg);
}

inline void Ellipse::Reflect(const Point& center) {
    focus1_ = ReflectPoint(focus1_, center);
    focus2_ = ReflectPoint(focus2_, center);
}

inline void Ellipse::Reflect(const Line& axis) {
    focus1_ = ReflectPoint(focus1_, axis);
    focus2_ = ReflectPoint(focus2_, axis);
}

inline void Ellipse::Scale(const Point& center, double coefficient) {
    focus1_ = ScalePoint(focus1_, center, coefficient);
    focus2_ = ScalePoint(focus2_, center, coefficient);
    dist_sum_ *= std::fabs(coefficient);
}

inline double Ellipse::SemiMajorAxis() const {
    return dist_sum_ / 2.0;
}

inline double Ellipse::SemiMinorAxis() const {
    double a = SemiMajorAxis();
    double c = FocalDistance();
    double b_sq = a * a - c * c;
    return b_sq > 0.0 ? std::sqrt(b_sq) : 0.0;
}

inline double Ellipse::FocalDistance() const {
    return Distance(focus1_, focus2_) / 2.0;
}
