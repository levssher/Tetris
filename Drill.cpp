#include "Drill.h"
#include "Board.h"

Drill::Drill(int x, int y) : Shape(SYMBOL) {
    points_vec.push_back(Point(x, y, Color::Red));
}

// A single square looks the same after any rotation, so there is nothing to do.
void Drill::rotate(bool /*clockwise*/) {
}

// Removes the block below and takes its place. With nothing below (floor too) it is done.
LandResult Drill::onLanding(Board& board) {
    Point below = points_vec[0];
    below.move(Direction::DOWN);
    if (!board.clearCell(below)) {
        return LandResult::GONE;
    }
    move(Direction::DOWN);
    return LandResult::KEEP_GOING;
}

Shape* Drill::clone() const {
    return new Drill(*this);   // the copy constructor, called where the exact type is known
}
