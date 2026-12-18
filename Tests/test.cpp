#include "pch.h"
#include "Player.h"
#include "Board.h"
#include "TetrominoShape.h"
#include "Drill.h"
#include "Laser.h"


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
    //Creates a greed with bottom line full and on row 18, 2 points in cols 8 and 9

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


// A Drill is a single square at the position it was created in, and rotating it changes nothing.
TEST(SpecialBlocks, DrillIsOneSquareAndDoesNotRotate) {
    Drill drill(5, 3);

    EXPECT_EQ(drill.getSize(), 1);
    EXPECT_EQ(drill.getPoint(0).getX(), 5);
    EXPECT_EQ(drill.getPoint(0).getY(), 3);

    drill.rotate(true);
    drill.rotate(false);

    EXPECT_EQ(drill.getPoint(0).getX(), 5);
    EXPECT_EQ(drill.getPoint(0).getY(), 3);
}

// A Laser is a single square too; it does not rotate, but it falls like any other piece.
TEST(SpecialBlocks, LaserIsOneSquareAndFalls) {
    Laser laser(7, 0);

    EXPECT_EQ(laser.getSize(), 1);

    laser.rotate(true);
    EXPECT_EQ(laser.getPoint(0).getX(), 7);
    EXPECT_EQ(laser.getPoint(0).getY(), 0);

    laser.move(Direction::DOWN);
    EXPECT_EQ(laser.getPoint(0).getX(), 7);
    EXPECT_EQ(laser.getPoint(0).getY(), 1);
}
