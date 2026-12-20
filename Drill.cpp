#include "Drill.h"

Drill::Drill(int x, int y) : Shape(SYMBOL) {
    points_vec.push_back(Point(x, y, Color::Red));
}

// A single square looks the same after any rotation, so there is nothing to do.
void Drill::rotate(bool /*clockwise*/) {
}

bool Drill::drillsDown() const {
    return true;
}

Shape* Drill::clone() const {
    return new Drill(*this);   // the copy constructor, called where the exact type is known
}
