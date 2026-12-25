#pragma once
#include "Player.h"

// A player run by the program: it plans each piece, then sends one action per tick (like a key).
// Abstract: each level says how often it hard drops and how often it places randomly.
class ComputerPlayer : public Player {
    // Weights of the four board measures: height, holes and bumpiness are bad, cleared lines good.
    static constexpr double HEIGHT_WEIGHT = -0.51;
    static constexpr double LINES_WEIGHT = 0.76;
    static constexpr double HOLES_WEIGHT = -0.36;
    static constexpr double BUMPINESS_WEIGHT = -0.18;
    static constexpr double DRILLED_HOLE_BONUS = 1.0;   // for each covered hole the Drill removes
    static constexpr int ROTATIONS = 4;   // a piece repeats after 4 rotations
    static constexpr int CCW_ROTATIONS = 3;   // 3 clockwise turns = 1 counterclockwise turn
    static constexpr int MAX_LOWERING = 3;   // rows a rotated copy may fall to fit

    int plannedPiece = 0;   // getPieceCount() of the piece the current plan is for
    int rotationsLeft = 0;  // clockwise turns still needed (CCW_ROTATIONS: one turn the other way)
    int targetX = 0;        // screen column the left side of the piece should reach
    bool randomPlacement = false;   // pick any reachable placement instead of the best one

    // Chooses rotationsLeft and targetX, starting from where the piece is now.
    void planPlacement();
    // Score of the board after dropping the piece rotated `rotations` times and moved `shift`
    // columns (negative = left).
    double scorePlacement(int rotations, int shift) const;
    // Drops that placement on `target` (a copy of the board) and returns the lines it cleared.
    int dropPiece(int rotations, int shift, Board& target) const;
    // A rotated copy of the falling piece, lowered (if the piece can fall) until it fits: near the
    // top a turn can stick out of the board. The caller deletes it.
    Shape* makeRotatedCopy(int rotations) const;
    // True if turning the piece `rotations` times gives the same piece as some smaller number of
    // turns (a square or the O looks the same after every turn).
    bool repeatsEarlierRotation(int rotations) const;
    static bool sameCells(const Shape& a, const Shape& b);
    // Sends the next turn. If the piece really turned, updates rotationsLeft and returns true.
    bool rotateOnce();
    bool canTurnSoon() const;   // the next turn fits, here or a few rows lower
    static int leftmostX(const Shape& shape);
    static int columnHeight(const Board& board, int col);
    static int aggregateHeight(const Board& board);
    static int bumpiness(const Board& board);
    static double scoreBoard(const Board& board, int linesCleared);

protected:
    // Hard drop every Nth piece; 0 = never. Always dropping would play too well (see bonus.txt).
    virtual int hardDropEvery() const = 0;
    // A random placement instead of the best one, about once in N pieces; 0 = never.
    virtual int mistakeEvery() const = 0;
    // True if Drill and Laser are always placed randomly (they are not used strategically).
    virtual bool placesSpecialsRandomly() const {
        return false;
    }

public:
    ComputerPlayer(int boardX, int boardY, PieceSequence& seq);

    static int holes(const Board& board);
    // Plans the falling piece and returns the board as it will look after that move.
    Board boardAfterMove();

    void handleKey(char key) override;   // the keyboard means nothing to a computer
    void think() override;               // called every tick; sends the next action
};
