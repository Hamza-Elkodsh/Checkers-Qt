// the board: starting position, reading and changing squares, counting and printing.
#include "Board.h"
#include <iostream>
#include <stdexcept>

// sets up the starting position
Board::Board() {
    reset();
}

// 12 black men on the top three rows and 12 red men on the bottom three
void Board::reset() {
    // empty the whole board first
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            grid[r][c] = Piece::Empty;
        }
    }

    // black starts at the top
    for (int blackrow = 0; blackrow < 3; blackrow++) {
        for (int blackcol = 0; blackcol < 8; blackcol++) {
            if (isDarkSquare(blackrow, blackcol)) {
                grid[blackrow][blackcol] = Piece::Black;
            }
        }
    }

    // red starts at the bottom
    for (int redrow = 5; redrow < 8; redrow++) {
        for (int redcol = 0; redcol < 8; redcol++) {
            if (isDarkSquare(redrow, redcol)) {
                grid[redrow][redcol] = Piece::Red;
            }
        }
    }
}

// true if the square exists
bool Board::inBounds(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

// pieces only stand on dark squares: those where row + column is odd
bool Board::isDarkSquare(int row, int col) {
    if (inBounds(row, col)) {
        return (row + col) % 2 == 1;
    } else {
        throw std::out_of_range("Board::isDarkSquare: position outside the board");
    }
}

// what stands on a square
Piece Board::getPiece(int row, int col) const {
    if (!inBounds(row, col)) {
        throw std::out_of_range("Board::getPiece: position outside the board");
    } else {
        return grid[row][col];
    }
}

// puts a piece on a square, or empties it
void Board::setPiece(int row, int col, Piece p) {
    if (!inBounds(row, col)) {
        throw std::out_of_range("Board::setPiece: position outside the board");
    } else {
        grid[row][col] = p;
    }
}

// how many pieces a player still has
int Board::countPieces(Player p1) const {
    int count = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (belongsTo(grid[r][c], p1)) {
                count++;
            }
        }
    }
    return count;
}

// column numbers on top, row numbers on the left.
// small letter = man, capital letter = king, dot = empty square
void Board::print() const {
    std::cout << "  0 1 2 3 4 5 6 7\n";
    for (int r = 0; r < 8; r++) {
        std::cout << r << ' ';
        for (int c = 0; c < 8; c++) {
            char ch = '.';
            switch (grid[r][c]) {
                case Piece::Red: ch = 'r'; break;
                case Piece::RedKing: ch = 'R'; break;
                case Piece::Black: ch = 'b'; break;
                case Piece::BlackKing: ch = 'B'; break;
                case Piece::Empty: ch = '.'; break;
            }
            std::cout << ch << ' ';
        }
        std::cout << '\n';
    }
}
