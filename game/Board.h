// the 8x8 board: where every piece stands. it knows nothing about turns or legal moves.
#pragma once
#include "Piece.h"

class Board {
public:
    // a new board starts in the standard starting position
    Board();
    void reset();

    // rows and columns go from 0 to 7
    static bool inBounds(int row, int col);
    static bool isDarkSquare(int row, int col);

    // both throw an out of range error for a square outside the board
    Piece getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece p);

    // counts men and kings
    int countPieces(Player p1) const;

    // draws the board as text, for the console version
    void print() const;

private:
    Piece grid[8][8];
};
