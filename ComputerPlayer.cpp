#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(int boardX, int boardY, PieceSequence& seq)
    : Player(boardX, boardY, seq) {}

void ComputerPlayer::handleKey(char /*key*/) {
}

// The planning comes with the levels; for now the computer does nothing.
void ComputerPlayer::think() {
}
