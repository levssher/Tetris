#include "TetrominoShape.h"

TetrominoShape::TetrominoShape(Tetromino t, int x, int y) : type(t) {
    points.resize(POINT_COUNT);
    switch (t) {
        case Tetromino::I:
            points[0] = Point(x,     y, Color::LightAqua);
            points[1] = Point(x + 1, y, Color::LightAqua);
            points[2] = Point(x + 2, y, Color::LightAqua);
            points[3] = Point(x + 3, y, Color::LightAqua);
            break;

        case Tetromino::O:
            points[0] = Point(x,     y,     Color::LightYellow);
            points[1] = Point(x + 1, y,     Color::LightYellow);
            points[2] = Point(x,     y + 1, Color::LightYellow);
            points[3] = Point(x + 1, y + 1, Color::LightYellow);
            break;

        case Tetromino::T:
            points[0] = Point(x,     y,     Color::LightPurple);
            points[1] = Point(x + 1, y,     Color::LightPurple);
            points[2] = Point(x + 2, y,     Color::LightPurple);
            points[3] = Point(x + 1, y + 1, Color::LightPurple);
            break;

        case Tetromino::S:
            points[0] = Point(x + 1, y,     Color::LightGreen);
            points[1] = Point(x + 1, y + 1, Color::LightGreen);
            points[2] = Point(x + 2, y,     Color::LightGreen);
            points[3] = Point(x,     y + 1, Color::LightGreen);
            break;

        case Tetromino::Z:
            points[0] = Point(x,     y,     Color::LightRed);
            points[1] = Point(x + 1, y,     Color::LightRed);
            points[2] = Point(x + 1, y + 1, Color::LightRed);
            points[3] = Point(x + 2, y + 1, Color::LightRed);
            break;

        case Tetromino::J:
            points[0] = Point(x,     y,     Color::LightBlue);
            points[1] = Point(x + 1, y + 1, Color::LightBlue);
            points[2] = Point(x,     y + 1, Color::LightBlue);
            points[3] = Point(x + 2, y + 1, Color::LightBlue);
            break;

        case Tetromino::L:
            points[0] = Point(x + 2, y,     Color::Yellow);
            points[1] = Point(x + 1, y + 1, Color::Yellow);
            points[2] = Point(x,     y + 1, Color::Yellow);
            points[3] = Point(x + 2, y + 1, Color::Yellow);
            break;
    }
}

void TetrominoShape::rotate(bool clockwise) {
    if (type == Tetromino::O) {
        return;
    }

    int px = points[PIVOT_INDEX].getX();
    int py = points[PIVOT_INDEX].getY();

    for (int i = 0; i < POINT_COUNT; i++) {
        int dx = points[i].getX() - px;
        int dy = points[i].getY() - py;

        int newX = clockwise ? (px - dy) : (px + dy);
        int newY = clockwise ? (py + dx) : (py - dx);

        points[i].setPosition(newX, newY);
    }
}
