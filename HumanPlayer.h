#pragma once
#include "Player.h"

// A player controlled from the keyboard. Its layout says which keys are its own.
class HumanPlayer : public Player {
public:
    enum class KeyLayout { P1, P2 };   // P1: a d w q s x    P2: j l i u k m

private:
    KeyLayout layout;

    static Action mapKeyP1(char key);
    static Action mapKeyP2(char key);

public:
    HumanPlayer(int boardX, int boardY, PieceSequence& seq, KeyLayout keyLayout);

    void handleKey(char key) override;   // a key of this player becomes an action
    void think() override;               // nothing to decide: a human decides with the keyboard
};
