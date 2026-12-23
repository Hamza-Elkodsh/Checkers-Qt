// the rules of movement: finds every legal move on a board. it never changes the board.
#pragma once
#include "Board.h"
#include "Move.h"

class MoveGenerator {
public:
    // adds every simple (non-capturing) move of the piece on this square to the list "out"
    static void addSimpleMoves(const Board& board, int row, int col,
                               joe::DoublyLinkedList<Move>& out);

    // adds every capturing move of the piece on this square to the list "out"
    static void addCaptureMoves(const Board& board, int row, int col,
                                joe::DoublyLinkedList<Move>& out);

    // every move the player may choose from. captures are forced
    static joe::DoublyLinkedList<Move> legalMoves(const Board& board, Player player);

    // true if a man of this player becomes a king on this row
    static bool isPromotionRow(Player owner, int row);

private:
    // follows every chain of jumps from one square (recursive, with backtracking)
    static void findJumps(const Board& board, Piece piece, Player owner, int row, int col,
                          Move& current, joe::DoublyLinkedList<Move>& out);
};
