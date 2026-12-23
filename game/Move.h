// one move, stored as lists because a multi-jump visits several squares.
#pragma once
#include "Piece.h"
#include "../joe/DoublyLinkedList.h"

struct Move {
    // the start square first, then every landing square
    joe::DoublyLinkedList<Position> path;

    // the squares of the enemy pieces that are jumped over
    joe::DoublyLinkedList<Position> captured;

    // true if the move takes at least one piece
    bool isCapture() const {
        return captured.getSize() > 0;
    }
};
