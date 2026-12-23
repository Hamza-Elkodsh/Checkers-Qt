// chooses moves for the computer. it only reads the game: the caller plays the move.
// both choices return a move with an empty path when there is no legal move.
#pragma once
#include "Game.h"

class ComputerPlayer {
public:
    // easy: any legal move
    static Move randomMove(const Game& game);

    // hard: looks "depth" moves ahead
    static Move bestMove(const Game& game, int depth);

private:
    static void applyMove(Board& board, Move& move);

    // a positive score is good for "me"
    static int evaluate(const Board& board, Player me);
    static int minimax(const Board& board, Player toMove, Player me, int depth);
};
