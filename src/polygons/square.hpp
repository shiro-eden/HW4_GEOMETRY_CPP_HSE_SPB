#pragma once

#include "../ellipses/circle.hpp"
#include "rectangle.hpp"

class Square : public Rectangle {
public:
    Square(const Point& first, const Point& second);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};

inline Square::Square(const Point& first, const Point& second)
    : Rectangle(first, second, 1.0) {}

inline Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[2]) / 2.0);
}

inline Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[1]) / 2.0);
}
