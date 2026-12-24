#include "shape.hpp"


bool Shape::operator!=(const Shape& another) const {
    return not(*this == another);
}
