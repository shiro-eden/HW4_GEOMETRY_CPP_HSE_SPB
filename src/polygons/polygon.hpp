#pragma once

#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <vector>

#include "../base/shape.hpp"
#include "../base/utils.hpp"
#include "../base/vector.hpp"

class Polygon : public Shape {
public:
    explicit Polygon(const std::vector<Point>& vertices);
    Polygon(std::initializer_list<Point> vertices);

    size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;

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
    Polygon() = default;

    double SignedArea() const;

    std::vector<Point> vertices_;

private:
    bool MatchesVerticesOrder(const Polygon& other, size_t shift, bool reversed) const;
    bool CheckSimilarity(const Polygon& other, bool require_congruent) const;
    static bool IsPointOnSegment(const Point& point, const Point& a, const Point& b);
};

inline Polygon::Polygon(const std::vector<Point>& vertices) : vertices_(vertices) {}

inline Polygon::Polygon(std::initializer_list<Point> vertices) : vertices_(vertices) {}

inline size_t Polygon::VerticesCount() const {
    return vertices_.size();
}

inline const std::vector<Point>& Polygon::GetVertices() const {
    return vertices_;
}

inline bool Polygon::IsConvex() const {
    size_t n = vertices_.size();
    if (n < 3) {
        return false;
    }

    int sign = 0;
    for (size_t i = 0; i < n; ++i) {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % n];
        const Point& c = vertices_[(i + 2) % n];
        double cross = Cross(b - a, c - b);
        if (detail::IsZero(cross)) {
            continue;
        }
        int cur_sign = cross > 0.0 ? 1 : -1;
        if (sign == 0) {
            sign = cur_sign;
        } else if (sign != cur_sign) {
            return false;
        }
    }
    return sign != 0;
}

inline double Polygon::Perimeter() const {
    if (vertices_.size() < 2) {
        return 0.0;
    }

    double res = 0.0;
    for (size_t i = 0; i + 1 < vertices_.size(); ++i) {
        res += Distance(
            vertices_[i],
            vertices_[i + 1]
        );
    }
    return res + Distance(vertices_.front(), vertices_.back());
}

inline double Polygon::Area() const {
    return std::fabs(SignedArea());
}

inline bool Polygon::operator==(const Shape& another) const {
    const auto* other = dynamic_cast<const Polygon*>(&another);
    if (other == nullptr or vertices_.size() != other->vertices_.size()) {
        return false;
    }

    size_t n = vertices_.size();
    if (n == 0) {
        return true;
    }

    for (size_t shift = 0; shift < n; ++shift) {
        if (MatchesVerticesOrder(*other, shift, false) or
            MatchesVerticesOrder(*other, shift, true)) {
            return true;
        }
    }
    return false;
}

inline bool Polygon::IsCongruentTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Polygon*>(&another);
    if (other == nullptr) {
        return false;
    }
    return CheckSimilarity(*other, true);
}

inline bool Polygon::IsSimilarTo(const Shape& another) const {
    const auto* other = dynamic_cast<const Polygon*>(&another);
    if (other == nullptr) {
        return false;
    }
    return CheckSimilarity(*other, false);
}

inline bool Polygon::ContainsPoint(const Point& point) const {
    size_t n = vertices_.size();
    if (n < 3) {
        return false;
    }

    bool inside = false;
    for (size_t i = 0; i < n; ++i) {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % n];
        if (IsPointOnSegment(point, a, b)) {
            return true;
        }
        if ((a.y > point.y) != (b.y > point.y)) {
            double x_intersect = a.x + (point.y - a.y) * (b.x - a.x) / (b.y - a.y);
            if (point.x < x_intersect) {
                inside = not inside;
            }
        }
    }
    return inside;
}

inline void Polygon::Rotate(const Point& center, double angle_deg) {
    for (Point& vertex : vertices_) {
        vertex = RotatePoint(vertex, center, angle_deg);
    }
}

inline void Polygon::Reflect(const Point& center) {
    for (Point& vertex : vertices_) {
        vertex = ReflectPoint(vertex, center);
    }
}

inline void Polygon::Reflect(const Line& axis) {
    for (Point& vertex : vertices_) {
        vertex = ReflectPoint(vertex, axis);
    }
}

inline void Polygon::Scale(const Point& center, double coefficient) {
    for (Point& vertex : vertices_) {
        vertex = ScalePoint(vertex, center, coefficient);
    }
}

inline double Polygon::SignedArea() const {
    size_t n = vertices_.size();
    if (n < 3) {
        return 0.0;
    }

    double sum = 0.0;
    const Point& origin = vertices_[0];
    for (size_t i = 1; i + 1 < n; ++i) {
        sum += Cross(vertices_[i] - origin, vertices_[i + 1] - origin);
    }
    return sum / 2.0;
}

inline bool Polygon::MatchesVerticesOrder(const Polygon& other, size_t shift, bool reversed) const {
    size_t n = vertices_.size();
    for (size_t i = 0; i < n; ++i) {
        size_t other_idx = reversed ? (shift + n - i) % n : (shift + i) % n;
        if (vertices_[i] != other.vertices_[other_idx]) {
            return false;
        }
    }
    return true;
}

inline bool Polygon::CheckSimilarity(const Polygon& other, bool require_congruent) const {
    size_t n = vertices_.size();
    if (n != other.vertices_.size()) {
        return false;
    }
    if (n < 2) {
        return true;
    }
    if (n == 2) {
        double d1 = Distance(vertices_[0], vertices_[1]);
        double d2 = Distance(other.vertices_[0], other.vertices_[1]);
        if (require_congruent) {
            return detail::IsEqual(d1, d2);
        }
        if (detail::IsZero(d1) or detail::IsZero(d2)) {
            return detail::IsZero(d1) and detail::IsZero(d2);
        }
        return true;
    }

    double k = 1.0;
    if (require_congruent) {
        if (not detail::IsEqual(Perimeter(), other.Perimeter())) {
            return false;
        }
    } else {
        double perim = Perimeter();
        double other_perim = other.Perimeter();
        if (detail::IsZero(perim) or detail::IsZero(other_perim)) {
            return detail::IsZero(perim) and detail::IsZero(other_perim);
        }
        k = other_perim / perim;
    }

    for (size_t dir = 0; dir < 2; ++dir) {
        size_t step = (dir == 0) ? 1 : n - 1;
        for (size_t shift = 0; shift < n; ++shift) {
            bool lengths_ok = true;
            size_t other_i = shift;
            for (size_t i = 0; i < n; ++i) {
                size_t other_next = (other_i + step) % n;
                double len_u = Distance(vertices_[i], vertices_[(i + 1) % n]);
                double len_v = Distance(other.vertices_[other_i], other.vertices_[other_next]);

                bool match = false;
                if (require_congruent) {
                    match = detail::IsEqual(len_u, len_v);
                } else if (len_u == 0.0) {
                    match = detail::IsZero(len_v);
                } else {
                    match = detail::IsEqual(len_v / (k * len_u), 1.0) or
                            (detail::IsZero(len_u) and detail::IsZero(len_v));
                }
                if (not match) {
                    lengths_ok = false;
                    break;
                }
                other_i = other_next;
            }
            if (not lengths_ok) {
                continue;
            }

            for (size_t s = 0; s < 2; ++s) {
                double sign = (s == 0) ? 1.0 : -1.0;
                bool angles_ok = true;
                other_i = shift;
                for (size_t i = 0; i < n; ++i) {
                    size_t i1 = (i + 1) % n;
                    size_t i2 = (i + 2) % n;
                    size_t oi1 = (other_i + step) % n;
                    size_t oi2 = (oi1 + step) % n;

                    Vector u1 = vertices_[i1] - vertices_[i];
                    Vector u2 = vertices_[i2] - vertices_[i1];
                    Vector v1 = other.vertices_[oi1] - other.vertices_[other_i];
                    Vector v2 = other.vertices_[oi2] - other.vertices_[oi1];

                    double len_u1 = u1.Length();
                    double len_u2 = u2.Length();
                    double len_v1 = v1.Length();
                    double len_v2 = v2.Length();
                    bool zero_u = len_u1 == 0.0 or len_u2 == 0.0;
                    bool zero_v = len_v1 == 0.0 or len_v2 == 0.0;
                    if (zero_u or zero_v) {
                        if (not zero_u or not zero_v) {
                            angles_ok = false;
                            break;
                        }
                        other_i = oi1;
                        continue;
                    }

                    u1 /= len_u1;
                    u2 /= len_u2;
                    v1 /= len_v1;
                    v2 /= len_v2;

                    if (not detail::IsEqual(Dot(u1, u2), Dot(v1, v2)) or
                        not detail::IsEqual(sign * Cross(u1, u2), Cross(v1, v2))) {
                        angles_ok = false;
                        break;
                    }
                    other_i = oi1;
                }
                if (angles_ok) {
                    return true;
                }
            }
        }
    }
    return false;
}

inline bool Polygon::IsPointOnSegment(const Point& point, const Point& a, const Point& b) {
    if (a == b) {
        return point == a;
    }

    Vector ab = b - a;
    Vector ap = point - a;
    double len = ab.Length();
    double perp_dist = std::fabs(Cross(ab, ap)) / len;
    if (not detail::IsZero(perp_dist)) {
        return false;
    }

    double proj = Dot(ap, ab) / len;
    return detail::IsLessOrEqual(0.0, proj) and detail::IsLessOrEqual(proj, len);
}
