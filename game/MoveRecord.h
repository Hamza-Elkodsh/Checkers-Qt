// everything that is needed to take a move back. the undo and redo stacks hold these.
#pragma once
#include "Move.h"

struct MoveRecord {
    // the move that was played (path and captured squares)
    Move move;

    // the piece before the move, so a man that became a king turns back into a man
    Piece movedPiece = Piece::Empty;

    // the jumped pieces, in the same order as the captured squares of the move
    joe::DoublyLinkedList<Piece> capturedPieces;

    // the draw counter before the move
    int quietMovesBefore = 0;

    // true if the move crowned a king
    bool promoted = false;
};
