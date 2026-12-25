#include "pch.h"
#include "Player.h"
#include "Board.h"
#include "TetrominoShape.h"
#include "Drill.h"
#include "Laser.h"
#include "BestComputer.h"


// Test Player::pointsForLines: 1 line -> 100, 2 -> 300, 3 -> 500, 4 -> 800.
TEST(PlayerScore, PointsForLines) {
    EXPECT_EQ(Player::pointsForLines(0), 0);
    EXPECT_EQ(Player::pointsForLines(1), 100);
    EXPECT_EQ(Player::pointsForLines(2), 300);
    EXPECT_EQ(Player::pointsForLines(3), 500);
    EXPECT_EQ(Player::pointsForLines(4), 800);
    EXPECT_EQ(Player::pointsForLines(-5), 0);
}

TEST(Garbage, GapsAreReusedWhileGarbageRemains){
    Board board(0, 0);
    board.addGarbageLines(1, 3, 7);   // step 1
    board.addGarbageLines(2);         // step 2

    for (int i = Board::ROWS-1; i > Board::ROWS-4; i--) {
        for (int j=0; j<Board::COLS; j++) {
            EXPECT_EQ(board.isBlocked(Point(j, i)), j!=3 && j!=7);
        }
    }

}

TEST(LineClear, FullRowIsRemovedAndBlocksAboveDrop) {
    Board board(0, 0);
    TetrominoShape s1(PieceType::I,0, 19);
    TetrominoShape s2(PieceType::I,4, 19);
    TetrominoShape s3(PieceType::O,8, 18);

    board.lock(s1);
    board.lock(s2);
    board.lock(s3);
    //Creates a grid with bottom line full and on row 18, 2 points in cols 8 and 9

    EXPECT_EQ(board.clearFullLines(), 1);

    //only cells in rows 19 cols 8 and 9 should be blocked
    for (int i = Board::ROWS-1; i > Board::ROWS-3; i--) {
        for (int j=0; j<Board::COLS; j++) {
            if (i==Board::ROWS-1)
                EXPECT_EQ(board.isBlocked(Point(j, i)), j == 8 || j == 9);
            else
                EXPECT_EQ(board.isBlocked(Point(j, i)), false);
        }
    }

}


// A hard drop is worth 20 points, and the Drill lands where it stops falling. On blocks it
// drills its column: one block removed per step, the other columns stay.
TEST(SpecialBlocks, DrillTest) {
    EXPECT_EQ(Player::HARD_DROP_POINTS, 20);

    Board board(0, 0);
    TetrominoShape s1(PieceType::I, 0, 19);
    TetrominoShape s2(PieceType::I, 0, 18);
    TetrominoShape s3(PieceType::I, 0, 17);
    board.lock(s1);
    board.lock(s2);
    board.lock(s3);
    //Creates a grid with rows 17-19 blocked in cols 0-3

    Drill drill(3, 0);
    while (board.canPlace(drill, Direction::DOWN)) {   // the hard drop
        drill.move(Direction::DOWN);
    }
    EXPECT_EQ(drill.getPoint(0).getY(), 16);   // it stopped on top of column 3

    //every step removes the block below it and moves into its place
    for (int row = 17; row < Board::ROWS; ++row) {
        EXPECT_EQ(drill.onLanding(board), LandResult::KEEP_GOING);
        EXPECT_EQ(drill.getPoint(0).getY(), row);
        EXPECT_FALSE(board.isBlocked(Point(3, row)));
    }

    //column 3 is empty, cols 0-2 are untouched
    for (int row = 17; row < Board::ROWS; ++row) {
        for (int col = 0; col < 4; ++col) {
            EXPECT_EQ(board.isBlocked(Point(col, row)), col != 3);
        }
    }

    //the drill is on the floor, nothing below it: it disappears and nothing was locked
    EXPECT_EQ(drill.onLanding(board), LandResult::GONE);
}

// A Laser fills the whole row it lands on, so that row is cleared like a full row:
TEST(SpecialBlocks, LaserTest) {
    Board board(0, 0);
    TetrominoShape o(PieceType::O, 8, 18);
    board.lock(o);
    //Creates a grid with 4 points: cols 8 and 9 on rows 18 and 19

    Laser laser(3, 0);
    while (board.canPlace(laser, Direction::DOWN)) {   // the hard drop
        laser.move(Direction::DOWN);
    }
    EXPECT_EQ(laser.getPoint(0).getY(), 19);
    EXPECT_EQ(laser.onLanding(board), LandResult::LOCK);
    board.lock(laser);

    //the laser filled all of row 19
    for (int col = 0; col < Board::COLS; ++col) {
        EXPECT_TRUE(board.isBlocked(Point(col, 19)));
    }

    EXPECT_EQ(board.clearFullLines(), 1);

}

// The computer gets an O and must drop it in the right corner, where it clears the bottom row.
TEST(ComputerMove, OPieceClearsTheRowInTheRightCorner) {
    Board board(0, 0);
    board.lock(TetrominoShape(PieceType::I, 0, 19));
    board.lock(TetrominoShape(PieceType::I, 4, 19));
    //Creates a grid with row 19 blocked in cols 0-7

    PieceSequence sequence({PieceType::O});
    BestComputer computer(0, 0, sequence);
    computer.setBoard(board);
    Board after = computer.boardAfterMove();

    //row 19 was cleared, only the upper half of the O is left in cols 8 and 9
    for (int col = 0; col < Board::COLS; ++col) {
        EXPECT_EQ(after.isFilled(19, col), col >= 8);
        EXPECT_FALSE(after.isFilled(18, col));
    }
}

// A hole is an empty cell with a block above it. Drilling a column removes its hole.
TEST(ComputerMove, HolesAreCountedAndDrilledAway) {
    Board board(0, 0);
    board.lock(TetrominoShape(PieceType::I, 0, 18));
    //Creates a grid with row 18 blocked in cols 0-3, so row 19 has 4 holes
    EXPECT_EQ(ComputerPlayer::holes(board), 4);

    Drill drill(3, 17);
    drill.onLanding(board);
    EXPECT_EQ(ComputerPlayer::holes(board), 3);
}
