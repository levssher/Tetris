#pragma once
#include "Direction.h"
#include "Console.h"

class Point {
    static constexpr char DEFAULT_CHAR = '*';

    int x = 1, y = 1;
    Color color = Color::White;

public:
    Point() = default;
    Point(int x1, int y1, Color myColor = Color::White)
        : x(x1), y(y1), color(myColor) {}

    void draw() const {
        draw(DEFAULT_CHAR);
    }
    void draw(char c) const;
    void move(Direction dir);

    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }
    Color getColor() const {
        return color;
    }
    void setPosition(int newX, int newY) {
        x = newX;
        y = newY;
    }
};


