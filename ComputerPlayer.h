#pragma once
#include "Player.h"

// A player controlled by the program: it sends actions through handleAction, exactly like
// the keys of a human do. The levels (best, good, novice) will derive from this class.
class ComputerPlayer : public Player {
public:
    ComputerPlayer(int boardX, int boardY, PieceSequence& seq);

    void handleKey(char key) override;   // the keyboard means nothing to a computer
    void think() override;               // called every tick; will send the next action
};
