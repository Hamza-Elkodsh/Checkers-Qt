// the computer opponent: a random choice for easy and minimax for hard.
#include "ComputerPlayer.h"
#include <cstdlib>

// easy: any legal move
Move ComputerPlayer::randomMove(const Game& game) {
    joe::DoublyLinkedList<Move> moves = game.getLegalMoves();
    if (game.isGameOver()) return Move();
    return moves.elemAt(std::rand() % moves.getSize());
}

// hard: tries every move and keeps the one with the best minimax score
Move ComputerPlayer::bestMove(const Game& game, int depth) {
    joe::DoublyLinkedList<Move> moves = game.getLegalMoves();
    if (game.isGameOver()) return Move();

    Player me = game.currentPlayer();
    std::size_t bestIndex = 0;
    int bestScore = 0;
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Board next = game.getBoard();
        applyMove(next, moves.elemAt(i));
        int score = minimax(next, opponent(me), me, depth - 1);
        if (i == 0 || score > bestScore) {
            bestScore = score;
            bestIndex = i;
        }
    }
    return moves.elemAt(bestIndex);
}

// plays a legal move directly on a board. no history is needed while thinking ahead
void ComputerPlayer::applyMove(Board& board, Move& move) {
    Position start = move.path.front();
    Position end = move.path.back();
    Piece piece = board.getPiece(start.row, start.col);

    board.setPiece(start.row, start.col, Piece::Empty);
    for (std::size_t i = 0; i < move.captured.getSize(); i++) {
        Position sq = move.captured.elemAt(i);
        board.setPiece(sq.row, sq.col, Piece::Empty);
    }

    // a man that reaches the last row becomes a king
    if (piece == Piece::Red && end.row == 0) piece = Piece::RedKing;
    if (piece == Piece::Black && end.row == 7) piece = Piece::BlackKing;
    board.setPiece(end.row, end.col, piece);
}

// a man is worth 1 and a king 2. my pieces count plus, the enemy pieces count minus
int ComputerPlayer::evaluate(const Board& board, Player me) {
    int score = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece p = board.getPiece(r, c);
            int value = isKing(p) ? 2 : 1;
            if (belongsTo(p, me)) score += value;
            else if (p != Piece::Empty) score -= value;
        }
    }
    return score;
}

// the best score i can reach if both sides play well for "depth" more moves
int ComputerPlayer::minimax(const Board& board, Player toMove, Player me, int depth) {
    joe::DoublyLinkedList<Move> moves = MoveGenerator::legalMoves(board, toMove);

    // the player to move has lost. adding the depth makes a quick win better than a slow one
    if (moves.isEmpty()) {
        return toMove == me ? -100 - depth : 100 + depth;
    }

    // far enough: judge the board as it is
    if (depth == 0) return evaluate(board, me);

    // try every move on a copy of the board and look at the answer to it.
    // on my turn i take the highest score, on the enemy turn he takes the lowest
    int best = 0;
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Board next = board;
        applyMove(next, moves.elemAt(i));
        int score = minimax(next, opponent(toMove), me, depth - 1);
        if (i == 0) best = score;
        else if (toMove == me && score > best) best = score;
        else if (toMove != me && score < best) best = score;
    }
    return best;
}
