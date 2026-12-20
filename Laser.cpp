#include "Laser.h"
#include "Board.h"

Laser::Laser(int x, int y) : Shape(SYMBOL) {
    points_vec.push_back(Point(x, y, Color::Red));
}

// A single square looks the same after any rotation, so there is nothing to do.
void Laser::rotate(bool /*clockwise*/) {
}

void Laser::activateLaser(Board& board) {
    board.fillRowByLaser(points_vec[0]);
}

Shape* Laser::clone() const {
    return new Laser(*this);   // the copy constructor, called where the exact type is known
}
