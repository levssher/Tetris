#pragma once
#include "ComputerPlayer.h"

// Hard drops every 20th piece, a random placement about once in 35 pieces.
class GoodComputer : public ComputerPlayer {
    static constexpr int HARD_DROP_EVERY = 20;
    static constexpr int MISTAKE_EVERY = 35;

    int hardDropEvery() const override {
        return HARD_DROP_EVERY;
    }
    int mistakeEvery() const override {
        return MISTAKE_EVERY;
    }

public:
    GoodComputer(int boardX, int boardY, PieceSequence& seq) : ComputerPlayer(boardX, boardY, seq) {}
};
