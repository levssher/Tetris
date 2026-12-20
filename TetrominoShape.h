#pragma once
#include "Shape.h"
#include "PieceType.h"

// One of the seven classic pieces (I, O, T, S, Z, J, L): four points("pixels").
class TetrominoShape : public Shape {
    static constexpr int POINT_COUNT = 4;
    static constexpr char SYMBOL = '*';

    // Every tetromino is built so that points[1] is its pivot, the block the others rotate around.
    static constexpr int PIVOT_INDEX = 1;

    PieceType type;

public:
    TetrominoShape(PieceType t, int x, int y);
    void rotate(bool clockwise) override;
    Shape* clone() const override;
};
