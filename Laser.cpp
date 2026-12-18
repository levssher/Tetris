#include "Laser.h"

Laser::Laser(int x, int y) : Shape(SYMBOL) {
    points_vec.push_back(Point(x, y, Color::Red));
}

// A single square looks the same after any rotation, so there is nothing to do.
void Laser::rotate(bool /*clockwise*/) {
}
