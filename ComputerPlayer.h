#pragma once
#include "Player.h"

// A player controlled by the program: it sends actions through handleAction, exactly like
// the keys of a human do. The levels (best, good, novice) will derive from this class.
//
// For every new piece it plans once: it tries each rotation and each column on a copy of
// the board and keeps the placement whose board scores best. Then, every tick, it sends
// one action towards that plan: rotate, then move sideways. It never drops the piece,
// gravity does, so the computer is not faster than a human.
class ComputerPlayer : public Player {
    // How much each measure of a board counts in its score (a measure of "how healthy").
    // Taller stacks, holes and bumpy surfaces are bad; cleared lines are good.
    static constexpr double HEIGHT_WEIGHT = -0.51;
    static constexpr double LINES_WEIGHT = 0.76;
    static constexpr double HOLES_WEIGHT = -0.36;
    static constexpr double BUMPINESS_WEIGHT = -0.18;
    static constexpr int ROTATIONS = 4;   // a piece looks the same again after 4 rotations
    static constexpr int MAX_LOWERING = 3;   // a rotated piece may need to fall a few rows to fit

    int plannedPiece = 0;   // getPieceCount() of the piece the current plan is for
    int rotationsLeft = 0;  // rotations still to send for the current piece
    int targetX = 0;        // screen column the left side of the piece should reach

    void planPlacement();
    // The score of dropping the current piece rotated `rotations` times and moved `shift`
    // columns (negative = left) from where it is now.
    double scorePlacement(int rotations, int shift) const;
    // A copy of the falling piece rotated `rotations` times. Near the top a rotated piece can
    // stick out of the board, so the copy is lowered until it fits (a real piece gets there
    // by falling). The caller deletes it.
    Shape* makeRotatedCopy(int rotations) const;
    bool rotateOnce();   // sends a rotation; true if the piece really turned
    static int leftmostX(const Shape& shape);
    static int columnHeight(const Board& board, int col);
    static int aggregateHeight(const Board& board);
    static int holes(const Board& board);
    static int bumpiness(const Board& board);
    static double scoreBoard(const Board& board, int linesCleared);

public:
    ComputerPlayer(int boardX, int boardY, PieceSequence& seq);

    void handleKey(char key) override;   // the keyboard means nothing to a computer
    void think() override;               // called every tick; sends the next action
};
