#pragma once
#include <vector>
#include "Point.h"

class Board;   // only used by reference here, so no #include is needed

// Base class of every falling piece (the seven tetrominoes and, later, the special blocks).
// A piece is a list of points; drawing, erasing and moving work the same way for all of
// them, so they are written once here. Only rotating differs between pieces.
class Shape {
protected:
    std::vector<Point> points_vec;   // filled by the constructor of each derived class
    char symbol;                 // the character this piece is drawn with

public:
    explicit Shape(char ch) : symbol(ch) {}
    virtual ~Shape() = default;   // so deleting a Shape* also destroys the derived part

    void draw() const;
    void erase() const;
    void move(Direction dir = Direction::DOWN);
    virtual void rotate(bool clockwise) = 0;

    // Called once, right after the piece has been locked into the board. Most pieces
    // do nothing; a special block can act on the board here.
    // True for a piece that, when it lands on a block, starts drilling down through the
    // blocks below it (one row per game cycle) instead of locking.
    virtual bool drillsDown() const {
        return false;
    }

    virtual void superBehaviour(Board& board) {}

    const Point& getPoint(int i) const {
        return points_vec[i];
    }
    int getSize() const {
        return static_cast<int>(points_vec.size());
    }
};
