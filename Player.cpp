#include "Player.h"
#include <iomanip>
#include <iostream>
#include "Console.h"
#include "Drill.h"
#include "Laser.h"
#include "TetrominoShape.h"

Player::Player(int boardX, int boardY, PieceSequence& seq)
    : board(boardX, boardY),
      sequence(seq),
      nextIndex(1),
      shape(createShape(seq.at(0), boardX + SPAWN_OFFSET_X, boardY)),
      spawnX(boardX + SPAWN_OFFSET_X),
      spawnY(boardY),
      previewX(boardX + PREVIEW_OFFSET_X),
      previewY(boardY + PREVIEW_OFFSET_Y),
      statsX(boardX + STATS_OFFSET_X),
      statsY(boardY + STATS_OFFSET_Y) {}

Player::~Player() {
    delete shape;
}

// The only place that decides which class a piece type becomes.
Shape* Player::createShape(PieceType type, int x, int y) {
    switch (type) {
        case PieceType::DRILL:
            return new Drill(x, y);
        case PieceType::LASER:
            return new Laser(x, y);
        default:   // the seven tetrominoes
            return new TetrominoShape(type, x, y);
    }
}

int Player::pointsForLines(int n) {
    switch (n) {
        case 1: return 100;
        case 2: return 300;
        case 3: return 500;
        case 4: return 800;
        default: return 0;
    }
}

int Player::garbageForLines(int n) {
    switch (n) {
        case 2: return 1;
        case 3: return 2;
        case 4: return 4;
        default: return 0;
    }
}

void Player::draw() {
    board.draw();
    if (alive) {
        shape->draw();
    }
    drawNextPreview();
    drawStats();
}

// Score on the "Score:" row, lines on the "Lines:" row below it. Padding to a fixed
// width overwrites any longer number that was printed before.
void Player::drawStats() const {
    gotoxy(statsX, statsY);
    std::cout << std::left << std::setw(STATS_WIDTH) << score;
    gotoxy(statsX, statsY + 1);
    std::cout << std::left << std::setw(STATS_WIDTH) << linesCleared << std::flush;
}

// Everything that happens when the falling piece settles: lock it, clear full rows,
// add the points, repaint if rows moved, then bring in the next piece.
void Player::lockPiece() {
    board.lock(*shape);
    shape->superBehaviour(board);
    int cleared = board.clearFullLines();
    if (cleared > 0) {
        linesCleared += cleared;
        score += pointsForLines(cleared);
        outgoingGarbage += garbageForLines(cleared);
        board.draw();
    }
    drawStats();
    spawnShape();
}

// A piece that rests on something either locks, or (a Drill that landed on a block)
// starts drilling. A Drill that lands on the floor has nothing to drill, so it locks.
void Player::landPiece() {
    if (shape->drillsDown()) {
        Point below = shape->getPoint(0);
        below.move(Direction::DOWN);
        if (board.hasBlockAt(below)) {
            drilling = true;
            return;
        }
    }
    lockPiece();
}

// The drill removes the block under it and takes its place. Reaching the floor ends it.
void Player::drillStep() {
    Point below = shape->getPoint(0);
    below.move(Direction::DOWN);
    shape->erase();
    if (!board.clearCell(below)) {
        drilling = false;
        spawnShape();
        return;
    }
    shape->move(Direction::DOWN);
    shape->draw();
}

int Player::takeOutgoingGarbage() {
    int lines = outgoingGarbage;
    outgoingGarbage = 0;
    return lines;
}

void Player::receiveGarbage(int count) {
    if (count <= 0 || !alive) {
        return;
    }

    bool survived = board.addGarbageLines(count);
    if (!survived) {
        alive = false;
        board.draw();
        return;
    }

    // If rising blocks now overlap the falling piece, lift it just enough to clear them.
    int lifted = 0;
    while (!board.canPlace(*shape) && lifted < count) {
        bool atTop = false;
        for (int i = 0; i < shape->getSize(); ++i) {
            if (shape->getPoint(i).getY() <= spawnY) {
                atTop = true;
                break;
            }
        }
        if (atTop) {
            break;
        }
        shape->move(Direction::UP);
        ++lifted;
    }

    if (!board.canPlace(*shape)) {
        alive = false;
    }

    board.draw();
    if (alive) {
        shape->draw();
    }
}

// The piece being held is sequence[nextIndex - 1], so the preview is sequence[nextIndex].
// at() creates that piece if this player is the first to need it, which keeps the shared
// sequence exactly one piece ahead of the fastest player.
void Player::drawNextPreview() {
    for (int row = 0; row < PREVIEW_HEIGHT; ++row) {
        gotoxy(previewX, previewY + row);
        for (int col = 0; col < PREVIEW_WIDTH; ++col) {
            std::cout << ' ';
        }
    }

    // A piece is created with its top-left corner at (previewX, previewY). Measure how big
    // it is, then move it so that it sits in the middle of the box.
    Shape* preview = createShape(sequence.at(nextIndex), previewX, previewY);
    int width = 1;
    int height = 1;
    for (int i = 0; i < preview->getSize(); ++i) {
        if (preview->getPoint(i).getX() - previewX + 1 > width) {
            width = preview->getPoint(i).getX() - previewX + 1;
        }
        if (preview->getPoint(i).getY() - previewY + 1 > height) {
            height = preview->getPoint(i).getY() - previewY + 1;
        }
    }
    for (int i = 0; i < (PREVIEW_WIDTH - width) / 2; ++i) {
        preview->move(Direction::RIGHT);
    }
    for (int i = 0; i < (PREVIEW_HEIGHT - height) / 2; ++i) {
        preview->move(Direction::DOWN);
    }
    preview->draw();
    delete preview;
}

void Player::beginTick() {
    lockedThisTick = false;
}

void Player::handleAction(Action action) {
    if (!alive || lockedThisTick || drilling) {   // a drilling Drill cannot be steered
        return;
    }

    switch (action) {
        case Action::LEFT:
            tryMove(Direction::LEFT);
            break;
        case Action::RIGHT:
            tryMove(Direction::RIGHT);
            break;
        case Action::ROTATE_CW:
            tryRotate(true);
            break;
        case Action::ROTATE_CCW:
            tryRotate(false);
            break;
        case Action::SOFT_DROP:
            for (int step = 0; step < 2; ++step) {
                if (!tryMove(Direction::DOWN)) {
                    break;
                }
            }
            break;
        case Action::HARD_DROP:
            shape->erase();
            while (board.canPlace(*shape, Direction::DOWN)) {
                shape->move(Direction::DOWN);
            }
            shape->draw();
            score += HARD_DROP_POINTS;
            lockedThisTick = true;
            landPiece();
            break;
        case Action::NONE:
            break;
    }
}

void Player::stepGravity() {
    if (!alive || lockedThisTick) {
        return;
    }

    if (drilling) {
        drillStep();
    } else if (!tryMove(Direction::DOWN)) {
        landPiece();
    }
}

bool Player::tryMove(Direction dir) {
    if (!board.canPlace(*shape, dir)) {
        return false;
    }
    shape->erase();
    shape->move(dir);
    shape->draw();
    return true;
}

bool Player::tryRotate(bool clockwise) {
    // Same idea: rotating the other way undoes a rotation exactly.
    shape->rotate(clockwise);
    if (board.canPlace(*shape)) {
        shape->rotate(!clockwise);
        shape->erase();
        shape->rotate(clockwise);
        shape->draw();
        return true;
    }
    shape->rotate(!clockwise);
    return false;
}

void Player::spawnShape() {
    delete shape;
    shape = createShape(sequence.at(nextIndex++), spawnX, spawnY);
    if (!board.canPlace(*shape)) {
        alive = false;
    } else {
        shape->draw();
    }
    drawNextPreview();
}
