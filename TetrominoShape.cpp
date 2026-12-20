#include "TetrominoShape.h"

TetrominoShape::TetrominoShape(PieceType t, int x, int y) : Shape(SYMBOL), type(t) {
    points_vec.resize(POINT_COUNT);
    switch (t) {
        case PieceType::I:
            points_vec[0] = Point(x,     y, Color::LightAqua);
            points_vec[1] = Point(x + 1, y, Color::LightAqua);
            points_vec[2] = Point(x + 2, y, Color::LightAqua);
            points_vec[3] = Point(x + 3, y, Color::LightAqua);
            break;

        case PieceType::O:
            points_vec[0] = Point(x,     y,     Color::LightYellow);
            points_vec[1] = Point(x + 1, y,     Color::LightYellow);
            points_vec[2] = Point(x,     y + 1, Color::LightYellow);
            points_vec[3] = Point(x + 1, y + 1, Color::LightYellow);
            break;

        case PieceType::T:
            points_vec[0] = Point(x,     y,     Color::LightPurple);
            points_vec[1] = Point(x + 1, y,     Color::LightPurple);
            points_vec[2] = Point(x + 2, y,     Color::LightPurple);
            points_vec[3] = Point(x + 1, y + 1, Color::LightPurple);
            break;

        case PieceType::S:
            points_vec[0] = Point(x + 1, y,     Color::LightGreen);
            points_vec[1] = Point(x + 1, y + 1, Color::LightGreen);
            points_vec[2] = Point(x + 2, y,     Color::LightGreen);
            points_vec[3] = Point(x,     y + 1, Color::LightGreen);
            break;

        case PieceType::Z:
            points_vec[0] = Point(x,     y,     Color::LightRed);
            points_vec[1] = Point(x + 1, y,     Color::LightRed);
            points_vec[2] = Point(x + 1, y + 1, Color::LightRed);
            points_vec[3] = Point(x + 2, y + 1, Color::LightRed);
            break;

        case PieceType::J:
            points_vec[0] = Point(x,     y,     Color::LightBlue);
            points_vec[1] = Point(x + 1, y + 1, Color::LightBlue);
            points_vec[2] = Point(x,     y + 1, Color::LightBlue);
            points_vec[3] = Point(x + 2, y + 1, Color::LightBlue);
            break;

        case PieceType::L:
            points_vec[0] = Point(x + 2, y,     Color::Yellow);
            points_vec[1] = Point(x + 1, y + 1, Color::Yellow);
            points_vec[2] = Point(x,     y + 1, Color::Yellow);
            points_vec[3] = Point(x + 2, y + 1, Color::Yellow);
            break;

        case PieceType::DRILL:
        case PieceType::LASER:
            break;   // not tetrominoes: createShape builds the Drill and the Laser itself
    }
}

void TetrominoShape::rotate(bool clockwise) {
    if (type == PieceType::O) {
        return;
    }

    int px = points_vec[PIVOT_INDEX].getX();
    int py = points_vec[PIVOT_INDEX].getY();

    for (int i = 0; i < POINT_COUNT; i++) {
        int dx = points_vec[i].getX() - px;
        int dy = points_vec[i].getY() - py;

        int newX = clockwise ? (px - dy) : (px + dy);
        int newY = clockwise ? (py + dx) : (py - dx);

        points_vec[i].setPosition(newX, newY);
    }
}

Shape* TetrominoShape::clone() const {
    return new TetrominoShape(*this);   // the copy constructor, called where the exact type is known
}
