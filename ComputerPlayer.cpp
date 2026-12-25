#include "ComputerPlayer.h"
#include <cstdlib>

ComputerPlayer::ComputerPlayer(int boardX, int boardY, PieceSequence& seq)
    : Player(boardX, boardY, seq) {}

void ComputerPlayer::handleKey(char /*key*/) {
}

void ComputerPlayer::think() {
    if (!isAlive()) {
        return;
    }

    if (plannedPiece != getPieceCount()) {   // a new piece appeared: plan for it
        bool mistake = mistakeEvery() > 0 && std::rand() % mistakeEvery() == 0;
        randomPlacement = mistake || (isSpecialPiece() && placesSpecialsRandomly());
        planPlacement();
        plannedPiece = getPieceCount();
    }

    if (rotationsLeft > 0) {
        if (!rotateOnce() && !canTurnSoon()) {   // blocked for good: choose again from here
            planPlacement();
        }
        return;
    }

    int x = leftmostX(getShape());
    if (x != targetX) {
        handleAction(x > targetX ? Action::LEFT : Action::RIGHT);
        if (leftmostX(getShape()) == x) {   // blocked: choose again from here
            planPlacement();
        }
    } else if (hardDropEvery() > 0 && getPieceCount() % hardDropEvery() == 0) {
        handleAction(Action::HARD_DROP);   // in its column: only every Nth piece falls at once
    }   // otherwise it waits and gravity does the dropping
}

// Tries every rotation and every column the piece can reach, and remembers the best one
// (or a random one when randomPlacement is set).
void ComputerPlayer::planPlacement() {
    bool found = false;
    bool clockwiseBlocked = false;
    double bestScore = 0;
    int candidates = 0;   // placements seen so far (for the random choice)

    for (int rotations = 0; rotations < ROTATIONS; ++rotations) {
        if (repeatsEarlierRotation(rotations)) {   // nothing new to try, and it cannot be sent
            continue;
        }
        if (clockwiseBlocked && rotations != CCW_ROTATIONS) {   // only the other way is left
            continue;
        }
        Shape* probe = makeRotatedCopy(rotations);
        if (!getBoard().canPlace(*probe)) {   // it cannot turn this far
            delete probe;
            clockwiseBlocked = true;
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
            ++candidates;
            double score = 0;
            bool take;
            if (randomPlacement) {   // each placement ends up chosen with the same chance
                take = std::rand() % candidates == 0;
            } else {
                score = scorePlacement(rotations, shift);
                take = !found || score > bestScore;
            }
            if (take) {
                found = true;
                bestScore = score;
                rotationsLeft = rotations;
                targetX = baseX + shift;
            }
        }
    }

    if (!found) {   // nothing fits: leave the piece where it is
        rotationsLeft = 0;
        targetX = leftmostX(getShape());
    }
}

bool ComputerPlayer::repeatsEarlierRotation(int rotations) const {
    Shape* turned = makeRotatedCopy(rotations);
    bool repeats = false;
    for (int earlier = 0; earlier < rotations && !repeats; ++earlier) {
        Shape* other = makeRotatedCopy(earlier);
        repeats = sameCells(*turned, *other);
        delete other;
    }
    delete turned;
    return repeats;
}

bool ComputerPlayer::sameCells(const Shape& a, const Shape& b) {
    for (int i = 0; i < a.getSize(); ++i) {
        if (a.getPoint(i).getX() != b.getPoint(i).getX() || a.getPoint(i).getY() != b.getPoint(i).getY()) {
            return false;
        }
    }
    return true;
}

bool ComputerPlayer::rotateOnce() {
    bool counterclockwise = rotationsLeft == CCW_ROTATIONS;
    Shape* before = getShape().clone();
    handleAction(counterclockwise ? Action::ROTATE_CCW : Action::ROTATE_CW);
    bool turned = !sameCells(*before, getShape());
    delete before;
    if (turned) {
        rotationsLeft = counterclockwise ? 0 : rotationsLeft - 1;
    }
    return turned;
}

bool ComputerPlayer::canTurnSoon() const {
    Shape* turned = makeRotatedCopy(rotationsLeft == CCW_ROTATIONS ? CCW_ROTATIONS : 1);
    bool fits = getBoard().canPlace(*turned);
    delete turned;
    return fits;
}

Shape* ComputerPlayer::makeRotatedCopy(int rotations) const {
    Shape* copy = getShape().clone();
    for (int i = 0; i < rotations; ++i) {
        copy->rotate(true);
    }
    Shape* falling = getShape().clone();   // the piece as it is now: can it really get that low?
    for (int i = 0; i < MAX_LOWERING && !getBoard().canPlace(*copy)
                    && getBoard().canPlace(*falling, Direction::DOWN); ++i) {
        falling->move(Direction::DOWN);
        copy->move(Direction::DOWN);
    }
    delete falling;
    return copy;
}

double ComputerPlayer::scorePlacement(int rotations, int shift) const {
    Board copy = getBoard();   // try it on a copy: the real board stays untouched
    int lines = dropPiece(rotations, shift, copy);
    double score = scoreBoard(copy, lines);
    if (getPieceType() == PieceType::DRILL) {   // aim it at covered holes
        score += DRILLED_HOLE_BONUS * (holes(getBoard()) - holes(copy));
    }
    return score;
}

int ComputerPlayer::dropPiece(int rotations, int shift, Board& target) const {
    Shape* piece = makeRotatedCopy(rotations);
    for (int i = 0; i < shift; ++i) {
        piece->move(Direction::RIGHT);
    }
    for (int i = 0; i > shift; --i) {
        piece->move(Direction::LEFT);
    }
    while (target.canPlace(*piece, Direction::DOWN)) {
        piece->move(Direction::DOWN);
    }

    // the same landing the real game runs
    LandResult result = piece->onLanding(target);
    while (result == LandResult::KEEP_GOING) {
        result = piece->onLanding(target);
    }
    if (result == LandResult::LOCK) {
        target.lock(*piece);
    }
    delete piece;
    return target.clearFullLines();
}

Board ComputerPlayer::boardAfterMove() {
    planPlacement();
    Shape* turned = makeRotatedCopy(rotationsLeft);
    int shift = targetX - leftmostX(*turned);
    delete turned;

    Board after = getBoard();
    dropPiece(rotationsLeft, shift, after);
    return after;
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
