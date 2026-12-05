#pragma once
#include <cstddef>
#include <cstdlib>
#include <vector>
#include "Tetromino.h"

// One shared list of upcoming pieces. Each player keeps its own index into it,
// so both players get the same pieces in the same order, at their own pace.
class PieceSequence {
    static constexpr int TETROMINO_TYPES = 7;   // I, O, T, S, Z, J, L (see Tetromino.h)

    std::vector<Tetromino> pieces;

public:
    // Returns the piece at position i. If nobody has reached i yet, random pieces are
    // generated up to i and remembered, so the next player to ask gets the same one.
    Tetromino at(std::size_t i) {
        while (pieces.size() <= i) {
            pieces.push_back(static_cast<Tetromino>(std::rand() % TETROMINO_TYPES));
        }
        return pieces[i];
    }
};
