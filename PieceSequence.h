#pragma once
#include <cstddef>
#include <cstdlib>
#include <vector>
#include "PieceType.h"

// One shared list of upcoming pieces. Each player keeps its own index into it,
// so both players get the same pieces in the same order, at their own pace.
class PieceSequence {
    static constexpr int TETROMINO_TYPES = 7;   // I, O, T, S, Z, J, L (the first values of PieceType)
    static constexpr int DRILL_PERCENT = 4;     // chance that a piece is a Drill
    static constexpr int LASER_PERCENT = 6;     // chance that a piece is a Laser
    static constexpr int PERCENT = 100;

    std::vector<PieceType> pieces;

    // One roll decides: 4% Drill, 6% Laser, otherwise one of the seven tetrominoes.
    static PieceType randomPiece() {
        int roll = std::rand() % PERCENT;
        if (roll < DRILL_PERCENT) {
            return PieceType::DRILL;
        }
        if (roll < DRILL_PERCENT + LASER_PERCENT) {
            return PieceType::LASER;
        }
        return static_cast<PieceType>(std::rand() % TETROMINO_TYPES);
    }

public:
    PieceSequence() = default;
    // Starts with these pieces; random ones follow when they run out.
    explicit PieceSequence(const std::vector<PieceType>& firstPieces) : pieces(firstPieces) {}

    // Returns the piece at position i. If nobody has reached i yet, random pieces are
    // generated up to i and remembered, so the next player to ask gets the same one.
    PieceType at(std::size_t i) {
        while (pieces.size() <= i) {
            pieces.push_back(randomPiece());
        }
        return pieces[i];
    }
};
