#pragma once

#include "../ellipses/circle.hpp"
#include "rectangle.hpp"

class Square : public Rectangle {
public:
    Square(const Point& first, const Point& second);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
