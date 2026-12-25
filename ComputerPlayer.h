#pragma once
#include "Player.h"

// A player run by the program: it plans each piece, then sends one action per tick (like a key).
// Only once in a while it hard drops (see hardDropEvery), otherwise gravity does the dropping.
class ComputerPlayer : public Player {
    // Weights of the four board measures: height, holes and bumpiness are bad, cleared lines good.
    static constexpr double HEIGHT_WEIGHT = -0.51;
    static constexpr double LINES_WEIGHT = 0.76;
    static constexpr double HOLES_WEIGHT = -0.36;
    static constexpr double BUMPINESS_WEIGHT = -0.18;
    static constexpr int ROTATIONS = 4;   // a piece repeats after 4 rotations
    static constexpr int MAX_LOWERING = 3;   // rows a rotated copy may fall to fit

    int plannedPiece = 0;   // getPieceCount() of the piece the current plan is for
    int rotationsLeft = 0;  // rotations still to send for the current piece
    int targetX = 0;        // screen column the left side of the piece should reach
    int hardDropEvery;      // hard drop every Nth piece; 0 = never

    void planPlacement();
    // Score of the board after dropping the piece rotated `rotations` times and moved `shift`
    // columns (negative = left).
    double scorePlacement(int rotations, int shift) const;
    // A rotated copy of the falling piece, lowered until it fits (near the top a turn can stick
    // out of the board). The caller deletes it.
    Shape* makeRotatedCopy(int rotations) const;
    bool rotateOnce();   // sends a rotation; true if the piece really turned
    static int leftmostX(const Shape& shape);
    static int columnHeight(const Board& board, int col);
    static int aggregateHeight(const Board& board);
    static int holes(const Board& board);
    static int bumpiness(const Board& board);
    static double scoreBoard(const Board& board, int linesCleared);

public:
    // How often each level hard drops. If it always did, it would play too well (see bonus.txt).
    static constexpr int BEST_HARD_DROP_EVERY = 10;
    static constexpr int GOOD_HARD_DROP_EVERY = 20;
    static constexpr int NOVICE_HARD_DROP_EVERY = 0;

    ComputerPlayer(int boardX, int boardY, PieceSequence& seq, int hardDropEvery);

    void handleKey(char key) override;   // the keyboard means nothing to a computer
    void think() override;               // called every tick; sends the next action
};
