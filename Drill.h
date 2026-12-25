#pragma once
#include "Shape.h"

// Special block: a single square drawn as 'V'.
class Drill : public Shape {
    static constexpr char SYMBOL = 'V';

public:
    Drill(int x, int y);
    void rotate(bool clockwise) override;
    Shape* clone() const override;
    LandResult onLanding(Board& board) override;   // drills one row down per call
};
