#pragma once
#include "Shape.h"

// Special block: a single square drawn as 'V'.
class Drill : public Shape {
    static constexpr char SYMBOL = 'V';

public:
    Drill(int x, int y);
    void rotate(bool clockwise) override;
    Shape* clone() const override;
    bool drillsDown() const override;   // after landing on a block it drills down through the column
};
