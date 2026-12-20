#include "ComputerPlayer.h"
#include <vector>

ComputerPlayer::ComputerPlayer(int boardX, int boardY, PieceSequence& seq)
    : Player(boardX, boardY, seq) {}

void ComputerPlayer::handleKey(char /*key*/) {
}

void ComputerPlayer::think() {
    if (!isAlive()) {
        return;
    }

    if (plannedPiece != getPieceCount()) {   // a new piece appeared: plan for it
        planPlacement();
        plannedPiece = getPieceCount();
    }

    if (rotationsLeft > 0) {
        if (rotateOnce()) {   // if it did not turn (no room yet), try again next tick
            --rotationsLeft;
        }
        return;
    }

    // Once the piece is in its column the computer waits: it only falls with gravity, the
    // computer never drops it (so it is not faster than a human who does not drop either).
    int x = leftmostX(getShape());
    if (x > targetX) {
        handleAction(Action::LEFT);
    } else if (x < targetX) {
        handleAction(Action::RIGHT);
    }
}

// Tries every rotation and every column the piece can reach, and remembers the best one.
void ComputerPlayer::planPlacement() {
    bool found = false;
    double bestScore = 0;

    for (int rotations = 0; rotations < ROTATIONS; ++rotations) {
        Shape* probe = makeRotatedCopy(rotations);
        if (!getBoard().canPlace(*probe)) {   // the rotated piece does not even fit here
            delete probe;
            continue;
        }
        int baseX = leftmostX(*probe);

        int leftSteps = 0;
        while (getBoard().canPlace(*probe, Direction::LEFT)) {
            probe->move(Direction::LEFT);
            ++leftSteps;
        }
        delete probe;

        probe = makeRotatedCopy(rotations);
        int rightSteps = 0;
        while (getBoard().canPlace(*probe, Direction::RIGHT)) {
            probe->move(Direction::RIGHT);
            ++rightSteps;
        }
        delete probe;

        for (int shift = -leftSteps; shift <= rightSteps; ++shift) {
            double score = scorePlacement(rotations, shift);
            if (!found || score > bestScore) {
                found = true;
                bestScore = score;
                rotationsLeft = rotations;
                targetX = baseX + shift;
            }
        }
    }

    if (!found) {   // nothing fits: just drop the piece where it is
        rotationsLeft = 0;
        targetX = leftmostX(getShape());
    }
}

bool ComputerPlayer::rotateOnce() {
    const Shape& piece = getShape();
    std::vector<Point> before;
    for (int i = 0; i < piece.getSize(); ++i) {
        before.push_back(piece.getPoint(i));
    }

    handleAction(Action::ROTATE_CW);

    for (int i = 0; i < piece.getSize(); ++i) {
        if (piece.getPoint(i).getX() != before[i].getX() || piece.getPoint(i).getY() != before[i].getY()) {
            return true;
        }
    }
    return false;
}

// A copy of the falling piece, rotated; it is built at the position of the current piece.
Shape* ComputerPlayer::makeRotatedCopy(int rotations) const {
    const Shape& current = getShape();
    int top = current.getPoint(0).getY();
    for (int i = 1; i < current.getSize(); ++i) {
        if (current.getPoint(i).getY() < top) {
            top = current.getPoint(i).getY();
        }
    }
    Shape* copy = createShape(getPieceType(), leftmostX(current), top);
    for (int i = 0; i < rotations; ++i) {
        copy->rotate(true);
    }
    for (int i = 0; i < MAX_LOWERING && !getBoard().canPlace(*copy); ++i) {
        copy->move(Direction::DOWN);
    }
    return copy;
}

double ComputerPlayer::scorePlacement(int rotations, int shift) const {
    Shape* piece = makeRotatedCopy(rotations);
    for (int i = 0; i < shift; ++i) {
        piece->move(Direction::RIGHT);
    }
    for (int i = 0; i > shift; --i) {
        piece->move(Direction::LEFT);
    }
    while (getBoard().canPlace(*piece, Direction::DOWN)) {
        piece->move(Direction::DOWN);
    }

    Board copy = getBoard();   // try it on a copy: the real board stays untouched
    if (piece->drillsDown()) {
        // a Drill removes every block below it, down to the floor
        Point below = piece->getPoint(0);
        below.move(Direction::DOWN);
        while (copy.clearCell(below)) {
            below.move(Direction::DOWN);
        }
    } else {
        copy.lock(*piece);
        piece->activateLaser(copy);   // does nothing unless the piece is a Laser
    }
    delete piece;

    int lines = copy.clearFullLines();
    return scoreBoard(copy, lines);
}

int ComputerPlayer::leftmostX(const Shape& shape) {
    int left = shape.getPoint(0).getX();
    for (int i = 1; i < shape.getSize(); ++i) {
        if (shape.getPoint(i).getX() < left) {
            left = shape.getPoint(i).getX();
        }
    }
    return left;
}

// Number of rows from the highest block of this column down to the floor (0 = empty).
int ComputerPlayer::columnHeight(const Board& board, int col) {
    for (int row = 0; row < Board::ROWS; ++row) {
        if (board.isFilled(row, col)) {
            return Board::ROWS - row;
        }
    }
    return 0;
}

int ComputerPlayer::aggregateHeight(const Board& board) {
    int total = 0;
    for (int col = 0; col < Board::COLS; ++col) {
        total += columnHeight(board, col);
    }
    return total;
}

// A hole is an empty cell that has a block somewhere above it in the same column.
int ComputerPlayer::holes(const Board& board) {
    int count = 0;
    for (int col = 0; col < Board::COLS; ++col) {
        bool blockAbove = false;
        for (int row = 0; row < Board::ROWS; ++row) {
            if (board.isFilled(row, col)) {
                blockAbove = true;
            } else if (blockAbove) {
                ++count;
            }
        }
    }
    return count;
}

// How uneven the surface is: the height differences between neighbouring columns, added up.
int ComputerPlayer::bumpiness(const Board& board) {
    int total = 0;
    for (int col = 0; col + 1 < Board::COLS; ++col) {
        int difference = columnHeight(board, col) - columnHeight(board, col + 1);
        total += (difference < 0) ? -difference : difference;
    }
    return total;
}

double ComputerPlayer::scoreBoard(const Board& board, int linesCleared) {
    return HEIGHT_WEIGHT * aggregateHeight(board)
         + LINES_WEIGHT * linesCleared
         + HOLES_WEIGHT * holes(board)
         + BUMPINESS_WEIGHT * bumpiness(board);
}
