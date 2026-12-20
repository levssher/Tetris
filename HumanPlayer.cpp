#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(int boardX, int boardY, PieceSequence& seq, KeyLayout keyLayout)
    : Player(boardX, boardY, seq), layout(keyLayout) {}

void HumanPlayer::handleKey(char key) {
    Action action = (layout == KeyLayout::P1) ? mapKeyP1(key) : mapKeyP2(key);
    if (action != Action::NONE) {
        handleAction(action);
    }
}

void HumanPlayer::think() {
}

Action HumanPlayer::mapKeyP1(char key) {
    switch (key) {
        case 'a': case 'A': return Action::LEFT;
        case 'd': case 'D': return Action::RIGHT;
        case 'w': case 'W': return Action::ROTATE_CW;
        case 'q': case 'Q': return Action::ROTATE_CCW;
        case 's': case 'S': return Action::SOFT_DROP;
        case 'x': case 'X': return Action::HARD_DROP;
        default: return Action::NONE;
    }
}

Action HumanPlayer::mapKeyP2(char key) {
    switch (key) {
        case 'j': case 'J': return Action::LEFT;
        case 'l': case 'L': return Action::RIGHT;
        case 'i': case 'I': return Action::ROTATE_CW;
        case 'u': case 'U': return Action::ROTATE_CCW;
        case 'k': case 'K': return Action::SOFT_DROP;
        case 'm': case 'M': return Action::HARD_DROP;
        default: return Action::NONE;
    }
}
