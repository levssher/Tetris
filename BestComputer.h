#pragma once
#include "ComputerPlayer.h"

// The strongest level: hard drops every 10th piece, never a random placement.
class BestComputer : public ComputerPlayer {
    static constexpr int HARD_DROP_EVERY = 10;
    static constexpr int MISTAKE_EVERY = 0;     // 0 = never

    int hardDropEvery() const override {
        return HARD_DROP_EVERY;
    }
    int mistakeEvery() const override {
        return MISTAKE_EVERY;
    }

public:
    BestComputer(int boardX, int boardY, PieceSequence& seq) : ComputerPlayer(boardX, boardY, seq) {}
};
