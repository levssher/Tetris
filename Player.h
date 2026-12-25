#pragma once
#include "Action.h"
#include "Board.h"
#include "Direction.h"
#include "PieceSequence.h"
#include "Shape.h"
#include "PieceType.h"

class Player {
    // Offsets from the board's top-left corner (they match the layout drawn by Screen)
    static constexpr int SPAWN_OFFSET_X = 3;      // where a new piece appears
    static constexpr int PREVIEW_OFFSET_X = 16;   // "Next" box
    static constexpr int PREVIEW_OFFSET_Y = 7;
    static constexpr int PREVIEW_WIDTH = 5;       // inside of the "Next" box (see Screen.h)
    static constexpr int PREVIEW_HEIGHT = 3;
    static constexpr int STATS_OFFSET_X = 22;     // score and lines numbers
    static constexpr int STATS_OFFSET_Y = 2;
    static constexpr int STATS_WIDTH = 7;         // digits reserved for each number

    static constexpr int SOFT_DROP_ROWS = 2;

    Board board;
    PieceSequence& sequence;   // shared with the other player
    std::size_t nextIndex;     // index of the "Next" piece = how many pieces were received so far
    Shape* shape;              // the falling piece, owned by this player
    int spawnX;
    int spawnY;
    int previewX;   // top-left of the 5x3 "Next" box interior on screen
    int previewY;
    int statsX;     // where the score and lines numbers are printed on screen
    int statsY;
    int score = 0;
    int linesCleared = 0;
    int outgoingGarbage = 0;
    bool alive = true;
    bool lockedThisTick = false;
    bool busy = false;   // the landed piece is still working (a Drill): no more input for it

    bool tryMove(Direction dir);
    bool tryRotate(bool clockwise);
    void lockPiece();
    void landPiece();    // the piece cannot fall further: let it act, then lock or remove it
    void spawnShape();
    void drawNextPreview();
    void drawStats() const;
    static Shape* createShape(PieceType type, int x, int y);

public:
    static constexpr int HARD_DROP_POINTS = 20;

    static int pointsForLines(int n);

    static int garbageForLines(int n);

    Player(int boardX, int boardY, PieceSequence& seq);
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    virtual ~Player();   // Game deletes players through a Player*

    // The two ways a player is driven, called by Game. Each subclass decides what they mean.
    virtual void handleKey(char key) = 0;   // a key was pressed on the keyboard
    virtual void think() = 0;               // once per tick: the chance to send an action

    void setBoard(const Board& newBoard) {   // start from a prepared board (used by the tests)
        board = newBoard;
    }
    void draw();
    void beginTick();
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

protected:
    // What the subclasses may use: the only way to move the piece is an Action, and they can
    // only look at the board and the piece.
    void handleAction(Action action);
    const Board& getBoard() const {
        return board;
    }
    const Shape& getShape() const {
        return *shape;
    }
    int getPieceCount() const {        // goes up by one with every new piece
        return static_cast<int>(nextIndex);
    }
    PieceType getPieceType() const {   // the kind of the falling piece
        return sequence.at(nextIndex - 1);
    }
    bool isSpecialPiece() const {      // the falling piece is a Drill or a Laser
        return getPieceType() == PieceType::DRILL || getPieceType() == PieceType::LASER;
    }
};
