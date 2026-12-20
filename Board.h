#pragma once
#include "Point.h"
#include "Shape.h"
#include "Cell.h"

class Board {
public:
    static constexpr int ROWS = 20;
    static constexpr int COLS = 10;

private:
    int offsetX, offsetY;
    Cell grid[ROWS][COLS];
    bool garbageRow[ROWS]{};
    int activeGarbageGap1 = -1;
    int activeGarbageGap2 = -1;

public:
    Board(int x, int y);
    bool isBlocked(const Point& p) const;
    bool canPlace(const Shape& s, Direction dir = Direction::STAY) const;   // fits after one step in dir? (STAY = where it is)
    void lock(const Shape& s);
    void draw() const;
    int clearFullLines();

    // Fills the whole row that `from` landed on, so that clearFullLines() removes it
    // like any other full row (used when a Laser lands).
    void fillRowByLaser(const Point& laser);

    // Empties the cell at this screen position (the grid only, nothing is drawn).
    // Returns false (and does nothing) if the position is outside the board.
    bool clearCell(const Point& p);

    // Is this grid cell (row 0 is the top row, column 0 the left one) filled with a block?
    bool isFilled(int row, int col) const {
        return !grid[row][col].isEmpty();
    }
    bool hasActiveGarbageLines() const;

    // Pushes existing blocks up by `count` rows and inserts `count` garbage lines
    // at the bottom, each with 8 solid blocks and 2 empty gap columns (`gap1`, `gap2`).
    // Returns false if any locked block is pushed above the top boundary (top-out).
    bool addGarbageLines(int count, int gap1, int gap2);

    // Same as above, reusing the active garbage gap columns if any garbage lines
    // remain on the board, or choosing two distinct random gap columns otherwise.
    bool addGarbageLines(int count);
};


