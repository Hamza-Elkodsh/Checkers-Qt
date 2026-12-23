// small helpers shared by the tests of the game.
#pragma once
#include "../game/MoveGenerator.h"

using MoveList = joe::DoublyLinkedList<Move>;

// a board with no pieces at all, so each test places only what it needs
inline Board emptyBoard() {
    Board b;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++) b.setPiece(r, c, Piece::Empty);
    return b;
}

// true if some move in the list ends on this square
inline bool hasMoveTo(MoveList& moves, int toRow, int toCol) {
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Move& m = moves.elemAt(i);
        Position last = m.path.back();
        if (last.row == toRow && last.col == toCol) return true;
    }
    return false;
}

// true if both boards have the same piece on every square
inline bool sameBoard(const Board& a, const Board& b) {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (a.getPiece(r, c) != b.getPiece(r, c)) return false;
    return true;
}
