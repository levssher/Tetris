#include <iostream>
#include "Point.h"
#include "Console.h"
#include "Colors.h"

void Point::draw(char c) const {
    gotoxy(x, y);
    Colors::apply(color);
    std::cout << c << std::flush;
    reset_color();
}

void Point::move(Direction dir) {
    switch (dir) {
        case Direction::UP:
            y--;
            break;
        case Direction::RIGHT:
            x++;
            break;
        case Direction::DOWN:
            y++;
            break;
        case Direction::LEFT:
            x--;
            break;
        case Direction::STAY:
            break;
    }
}
