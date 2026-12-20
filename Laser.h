#pragma once
#include "Shape.h"

// Special block: a single square drawn as '*'. It never rotates.
class Laser : public Shape {
    static constexpr char SYMBOL = '*';

public:
    Laser(int x, int y);
    void rotate(bool clockwise) override;
    Shape* clone() const override;
    void activateLaser(Board& board) override;   // fills the row it landed on, so it gets cleared
};
