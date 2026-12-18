#pragma once
#include "Shape.h"
#include "Tetromino.h"

// One of the seven classic pieces (I, O, T, S, Z, J, L): four points("pixels").
class TetrominoShape : public Shape {
    static constexpr int POINT_COUNT = 4;
    static constexpr char SYMBOL = '*';

    // Every tetromino is built so that points[1] is its pivot, the block the others rotate around.
    static constexpr int PIVOT_INDEX = 1;

    Tetromino type;

public:
    TetrominoShape(Tetromino t, int x, int y);
    void rotate(bool clockwise) override;
};
