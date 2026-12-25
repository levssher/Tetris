#pragma once
#include <vector>
#include "Point.h"

class Board;   // only used by reference here, so no #include is needed

// What the player does with a piece after onLanding(): lock it into the board, call
// onLanding() again next cycle, or just remove it.
enum class LandResult { LOCK, KEEP_GOING, GONE };

// Base class of every falling piece (the seven tetrominoes and, the special blocks).
// A piece is a list of points; Only rotating function differs between pieces.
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

    // A copy of this piece (same kind, place and orientation); a base pointer cannot copy itself.
    // The caller owns the result and must delete it.
    virtual Shape* clone() const = 0;

    // The special behaviour when the piece cannot fall any further. Changes the board data only
    // (the player redraws). A normal tetromino does nothing and gets locked.
    virtual LandResult onLanding(Board& /*board*/) {
        return LandResult::LOCK;
    }

    const Point& getPoint(int i) const {
        return points_vec[i];
    }
    int getSize() const {
        return static_cast<int>(points_vec.size());
    }
};
