#pragma once
#include "Point.h"
#include "Tetromino.h"

class Shape {
public:
    static constexpr int SIZE = 4;

private:
    // Every tetromino is built so that shape[1] is its pivot, the block the others rotate around.
    static constexpr int PIVOT_INDEX = 1;

    Point shape[SIZE];
    Tetromino type;

public:
    Shape(Tetromino t, int x, int y);
    void draw() const;
    void erase() const;
    void move(Direction dir = Direction::DOWN);
    void rotate(bool clockwise);
    const Point& getPoint(int i) const {
        return shape[i];
    }
};

