#pragma once
#include "Action.h"
#include "Board.h"
#include "Direction.h"
#include "PieceSequence.h"
#include "TetrominoShape.h"
#include "Tetromino.h"

class Player {
    // Offsets from the board's top-left corner (they match the layout drawn by Screen)
    static constexpr int SPAWN_OFFSET_X = 3;      // where a new piece appears
    static constexpr int PREVIEW_OFFSET_X = 16;   // "Next" box
    static constexpr int PREVIEW_OFFSET_Y = 7;
    static constexpr int STATS_OFFSET_X = 22;     // score and lines numbers
    static constexpr int STATS_OFFSET_Y = 2;
    static constexpr int STATS_WIDTH = 7;         // digits reserved for each number

    Board board;
    PieceSequence& sequence;   // shared with the other player
    std::size_t nextIndex;     // this player's own position in the sequence
    TetrominoShape shape;
    int spawnX;
    int spawnY;
    int previewX;   // top-left of the 4x2 "Next" box interior on screen
    int previewY;
    int statsX;     // where the score and lines numbers are printed on screen
    int statsY;
    int score = 0;
    int linesCleared = 0;
    int outgoingGarbage = 0;
    bool alive = true;
    bool lockedThisTick = false;

    bool tryMove(Direction dir);
    bool tryRotate(bool clockwise);
    void lockPiece();
    void spawnShape();
    void drawNextPreview();
    void drawStats() const;

public:
    static constexpr int HARD_DROP_POINTS = 20;

    static int pointsForLines(int n);

    static int garbageForLines(int n);

    Player(int boardX, int boardY, PieceSequence& seq);
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    void draw();
    void beginTick();
    void handleAction(Action action);
    void stepGravity();
    int takeOutgoingGarbage();
    void receiveGarbage(int count);
    bool isAlive() const {
        return alive;
    }
    int getScore() const {
        return score;
    }
    int getLinesCleared() const {
        return linesCleared;
    }
};
