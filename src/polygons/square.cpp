#include "square.hpp"


Square::Square(const Point& first, const Point& second) : Rectangle(first, second, 1.0) {}


Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[2]) / 2.0);
}

Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(vertices_[0], vertices_[1]) / 2.0);
}
