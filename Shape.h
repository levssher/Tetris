#pragma once
#include <vector>
#include "Point.h"

// Base class of every falling piece (the seven tetrominoes and, later, the special blocks).
// A piece is a list of points; drawing, erasing and moving work the same way for all of
// them, so they are written once here. Only rotating differs between pieces.
class Shape {
protected:
    std::vector<Point> points;   // filled by the constructor of each derived class

public:
    virtual ~Shape() = default;   // so deleting a Shape* also destroys the derived part

    void draw() const;
    void erase() const;
    void move(Direction dir = Direction::DOWN);
    virtual void rotate(bool clockwise) = 0;

    const Point& getPoint(int i) const {
        return points[i];
    }
    int getSize() const {
        return static_cast<int>(points.size());
    }
};
