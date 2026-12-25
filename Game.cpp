#include "Game.h"
#include "Console.h"
#include "BestComputer.h"
#include "GoodComputer.h"
#include "NoviceComputer.h"

Game::Game(PlayerKind left, PlayerKind right)
    : player1(makePlayer(left, P1_BOARD_X, HumanPlayer::KeyLayout::P1, sequence)),
      player2(makePlayer(right, P2_BOARD_X, HumanPlayer::KeyLayout::P2, sequence)) {}

Player* Game::makePlayer(PlayerKind kind, int boardX, HumanPlayer::KeyLayout layout,
                         PieceSequence& seq) {
    switch (kind) {
        case PlayerKind::Best:
            return new BestComputer(boardX, BOARD_Y, seq);
        case PlayerKind::Good:
            return new GoodComputer(boardX, BOARD_Y, seq);
        case PlayerKind::Novice:
            return new NoviceComputer(boardX, BOARD_Y, seq);
        case PlayerKind::Human:
            break;
    }
    return new HumanPlayer(boardX, BOARD_Y, seq, layout);
}

Game::~Game() {
    delete player1;
    delete player2;
}

// Runs until the match ends (Finished) or ESC is pressed (Paused). Calling run() again
// on a paused game redraws everything and resumes it.
Game::Result Game::run() {
    paused = false;
    screen.draw();
    player1->draw();
    player2->draw();

    while (!gameOver) {
        player1->beginTick();
        player2->beginTick();

        handleInput();
        if (paused) {
            return Result::Paused;
        }
        player1->think();
        player2->think();
        deliverGarbage();
        if (!player1->isAlive() || !player2->isAlive()) {
            gameOver = true;
            break;
        }

        // Gravity pulls the piece down once every GRAVITY_TICKS ticks (5 x 50 ms = 250 ms)
        if (tick % GRAVITY_TICKS == 0) {
            updateGravity();
            deliverGarbage();
            if (!player1->isAlive() || !player2->isAlive()) {
                gameOver = true;
                break;
            }
        }

        sleep_ms(TICK_MS);
        tick++;
    }
    return Result::Finished;
}

// The player who is still alive wins. If both topped out in the same tick, the higher
// score wins; equal scores are a tie.
Game::Winner Game::getWinner() const {
    if (!player1->isAlive() && player2->isAlive()) {
        return Winner::Player2;
    }
    if (!player2->isAlive() && player1->isAlive()) {
        return Winner::Player1;
    }
    if (player1->getScore() > player2->getScore()) {
        return Winner::Player1;
    }
    if (player2->getScore() > player1->getScore()) {
        return Winner::Player2;
    }
    return Winner::Tie;
}

void Game::handleInput() {
    while (check_kbhit()) {
        char key = static_cast<char>(get_single_char());

        if (key == ESC_KEY) {
            if (check_kbhit()) {
                int next = get_single_char();
                if (next == '[') {
                    // ANSI CSI sequence (e.g. arrow keys): ends at a byte in 0x40..0x7E
                    while (check_kbhit()) {
                        int seq = get_single_char();
                        if (seq >= CSI_FINAL_MIN && seq <= CSI_FINAL_MAX) {
                            break;
                        }
                    }
                } else if (next == 'O' && check_kbhit()) {
                    // ANSI SS3 sequence (e.g. F1-F4): one trailing byte
                    get_single_char();
                }
                continue;
            }
            paused = true;
            return;
        }

        // On Windows, arrow/function keys arrive as two codes (a 0 or 224 prefix, then a
        // scan code such as 'M' for right-arrow). Swallow both so they cannot act as moves.
        if (key == 0 || static_cast<unsigned char>(key) == WIN_KEY_PREFIX) {
            if (check_kbhit()) {
                get_single_char();
            }
            continue;
        }

        player1->handleKey(key);
        player2->handleKey(key);
    }
}

void Game::updateGravity() {
    player1->stepGravity();
    player2->stepGravity();
}

void Game::deliverGarbage() {
    int toP2 = player1->takeOutgoingGarbage();
    int toP1 = player2->takeOutgoingGarbage();
    if (toP2 > 0) {
        player2->receiveGarbage(toP2);
    }
    if (toP1 > 0) {
        player1->receiveGarbage(toP1);
    }
}
