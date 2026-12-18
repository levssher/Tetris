#pragma once

// Every kind of falling piece. The first seven are the classic tetrominoes; the last two
// are the special single-square blocks.
enum class PieceType {
    I,
    O,
    T,
    S,
    Z,
    J,
    L,
    DRILL,
    LASER
};
