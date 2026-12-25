#pragma once
#include "Player.h"

// A player run by the program: it plans each piece, then sends one action per tick (like a key).
// Abstract: each level (BestComputer, GoodComputer, NoviceComputer) says how often it hard
// drops and how often it makes a random placement. Otherwise gravity does the dropping.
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

    // randomChoice: pick any reachable rotation and column instead of the best one.
    void planPlacement(bool randomChoice);
    // Score of the board after dropping the piece rotated `rotations` times and moved `shift`
    // columns (negative = left).
    double scorePlacement(int rotations, int shift) const;
    // A rotated copy of the falling piece, lowered until it fits (near the top a turn can stick
    // out of the board). The caller deletes it.
    Shape* makeRotatedCopy(int rotations) const;
    // True if turning the piece `rotations` times gives the same piece as some smaller number of
    // turns (a square or the O looks the same after every turn).
    bool repeatsEarlierRotation(int rotations) const;
    static bool sameCells(const Shape& a, const Shape& b);
    bool rotateOnce();   // sends a rotation; true if the piece really turned
    static int leftmostX(const Shape& shape);
    static int columnHeight(const Board& board, int col);
    static int aggregateHeight(const Board& board);
    static int holes(const Board& board);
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

    void handleKey(char key) override;   // the keyboard means nothing to a computer
    void think() override;               // called every tick; sends the next action
};
