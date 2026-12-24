#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

#include "../base/shape.hpp"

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
