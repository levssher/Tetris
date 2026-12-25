#pragma once
#include "Action.h"
#include "PieceSequence.h"
#include "HumanPlayer.h"
#include "Player.h"
#include "Screen.h"

class Game {
public:
    enum class PlayerKind { Human, Best, Good, Novice };   // who plays a side

private:
    static constexpr int P1_BOARD_X = 10;
    static constexpr int P2_BOARD_X = 50;
    static constexpr int BOARD_Y = 0;
    // One tick = one pass of the game loop: both players act in the same step, so the game stays fair and in sync.
    static constexpr int TICK_MS = 50;
    static constexpr int GRAVITY_TICKS = 5;
    static constexpr char ESC_KEY = 27;
    static constexpr int WIN_KEY_PREFIX = 224;   // first code of an arrow/function key on Windows
    static constexpr int CSI_FINAL_MIN = 0x40;   // an ANSI "ESC [" sequence ends with a byte in this range
    static constexpr int CSI_FINAL_MAX = 0x7E;

    Screen screen;
    PieceSequence sequence;   // declared before the players, which keep a reference to it
    Player* player1;   // owned by the game: a human or a computer
    Player* player2;
    int tick = 0;
    bool gameOver = false;
    bool paused = false;

    // Creates a player of the given kind; a human uses the key layout of its side.
    static Player* makePlayer(PlayerKind kind, int boardX, HumanPlayer::KeyLayout layout,
                              PieceSequence& seq);

    void handleInput();
    void updateGravity();
    void deliverGarbage();

public:
    enum class Result { Paused, Finished };   // Paused: ESC pressed (can resume). Finished: a player died.
    enum class Winner { Player1, Player2, Tie };

    Game(PlayerKind left, PlayerKind right);
    ~Game();
    Game(const Game&) = delete;            // players hold a reference to this->sequence, not allowed copy constructor
    Game& operator=(const Game&) = delete; // neither = allowed
    Result run();
    Winner getWinner() const;   // used once run() returned Finished
    int getScore1() const { return player1->getScore(); }
    int getScore2() const { return player2->getScore(); }
    int getLines1() const { return player1->getLinesCleared(); }
    int getLines2() const { return player2->getLinesCleared(); }
};
