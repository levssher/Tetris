#pragma once
#include "ComputerPlayer.h"

// Never hard drops, a random placement about once in 8 pieces, specials always random.
class NoviceComputer : public ComputerPlayer {
    static constexpr int HARD_DROP_EVERY = 0;   // 0 = never
    static constexpr int MISTAKE_EVERY = 8;

    int hardDropEvery() const override {
        return HARD_DROP_EVERY;
    }
    int mistakeEvery() const override {
        return MISTAKE_EVERY;
    }
    bool placesSpecialsRandomly() const override {
        return true;
    }

public:
    NoviceComputer(int boardX, int boardY, PieceSequence& seq) : ComputerPlayer(boardX, boardY, seq) {}
};
