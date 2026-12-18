#include "Board.h"
#include "Colors.h"
#include <cstdlib>

Board::Board(int x, int y) : offsetX(x), offsetY(y) {
}

bool Board::isBlocked(const Point& p) const {
    int col = p.getX() - offsetX;
    int row = p.getY() - offsetY;

    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) {
        return true; // hit wall or floor
    }
    return !grid[row][col].isEmpty() ; // hit a landed piece
}

// Asks "would the shape fit after one step in direction dir?" without moving the shape:
// each point is copied, the copy is moved, and the copy is checked. With STAY (the default)
// it asks whether the shape fits exactly where it is.
bool Board::canPlace(const Shape& s, Direction dir) const {
    for (int i = 0; i < s.getSize(); ++i) {
        Point p = s.getPoint(i);
        p.move(dir);
        if (isBlocked(p)) {
            return false;
        }
    }
    return true;
}

void Board::lock(const Shape& s) { //locks the shape in the grid
    for (int i = 0; i < s.getSize(); ++i) {
        int col = s.getPoint(i).getX() - offsetX;
        int row = s.getPoint(i).getY() - offsetY;
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            grid[row][col].updateCell(s.getPoint(i).getColor());
        }
    }
}

// Repaints every cell of the board, empty ones included (an empty cell prints a
// space), so stale blocks are erased after rows move or the screen is cleared.
void Board::draw() const {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            gotoxy(offsetX + c, offsetY + r);
            Colors::apply(grid[r][c].getColor());
            std::cout << grid[r][c].getChar();
        }
    }
    reset_color();
    std::cout << std::flush;
}

void Board::fillRowByLaser(const Point& laser) {
    int row = laser.getY() - offsetY;
    if (row < 0 || row >= ROWS) {
        return;
    }
    for (int c = 0; c < COLS; ++c) {
        grid[row][c].updateCell(laser.getColor());
    }
}

bool Board::hasBlockAt(const Point& p) const {
    int col = p.getX() - offsetX;
    int row = p.getY() - offsetY;
    return col >= 0 && col < COLS && row >= 0 && row < ROWS && !grid[row][col].isEmpty();
}

bool Board::clearCell(const Point& p) {
    int col = p.getX() - offsetX;
    int row = p.getY() - offsetY;
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) {
        return false;
    }
    grid[row][col] = Cell();   // an empty cell
    gotoxy(offsetX + col, offsetY + row);
    std::cout << ' ' << std::flush;
    return true;
}

// Removes every full row and drops the rows above it by one. Returns how many
// rows were removed (0-4 for a single locked piece). Does not redraw.
int Board::clearFullLines() {
    int cleared = 0;
    int row = ROWS - 1;
    while (row >= 0) {
        bool full = true;
        for (int c = 0; c < COLS; ++c) {
            if (grid[row][c].isEmpty()) {
                full = false;
                break;
            }
        }
        if (!full) {
            --row;
            continue;
        }
        for (int r = row; r > 0; --r) {
            for (int c = 0; c < COLS; ++c) {
                grid[r][c] = grid[r - 1][c];
            }
            garbageRow[r] = garbageRow[r - 1];
        }
        for (int c = 0; c < COLS; ++c) {
            grid[0][c] = Cell();
        }
        garbageRow[0] = false;
        ++cleared;
        // No --row here: the row we stand on now holds what used to be above it,
        // and that row may be full too.
    }
    return cleared;
}

bool Board::hasActiveGarbageLines() const {
    for (int r = 0; r < ROWS; ++r) {
        if (garbageRow[r]) {
            return true;
        }
    }
    return false;
}

bool Board::addGarbageLines(int count, int gap1, int gap2) {
    if (count <= 0) {
        return true;
    }

    bool survived = true;
    if (count > ROWS) {
        survived = false;
        count = ROWS;
    }

    for (int r = 0; r < count && survived; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (!grid[r][c].isEmpty()) {
                survived = false;
                break;
            }
        }
    }

    for (int r = 0; r < ROWS - count; ++r) {
        for (int c = 0; c < COLS; ++c) {
            grid[r][c] = grid[r + count][c];
        }
        garbageRow[r] = garbageRow[r + count];
    }

    for (int r = ROWS - count; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (c == gap1 || c == gap2) {
                grid[r][c] = Cell();
            } else {
                grid[r][c] = Cell('*', Color::Gray);
            }
        }
        garbageRow[r] = true;
    }

    activeGarbageGap1 = gap1; //keeps active gaps, so next garbage lines will reuse them
    activeGarbageGap2 = gap2;

    return survived;
}

bool Board::addGarbageLines(int count) {
    if (count <= 0) {
        return true;
    }

    if (hasActiveGarbageLines()) {
        return addGarbageLines(count, activeGarbageGap1, activeGarbageGap2);
    }

    int gap1 = std::rand() % COLS;
    int gap2 = std::rand() % (COLS - 1);
    if (gap2 >= gap1) {
        ++gap2;
    }
    return addGarbageLines(count, gap1, gap2);
}
