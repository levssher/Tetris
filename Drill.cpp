#include "Drill.h"

Drill::Drill(int x, int y) : Shape(SYMBOL) {
    points_vec.push_back(Point(x, y, Color::BrightWhite));
}

// A single square looks the same after any rotation, so there is nothing to do.
void Drill::rotate(bool /*clockwise*/) {
}
