#include "Coordinates.h"
#include <algorithm>
#include <cstdlib>

Coordinates::Coordinates(int px, int py):x(px), y(py){}

bool Coordinates::operator==(const Coordinates& other) const {
    return this->x == other.x && this->y == other.y;
}

int Coordinates::getX() const{
    return x;
}

int Coordinates::getY() const{
    return y;
}

int Coordinates::distanceTo(const Coordinates& other) const{
    int dx = std::abs(x - other.x);
    int dy = std::abs(y - other.y);
    return std::max(dx, dy);
}