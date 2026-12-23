// the game itself: turns, moves, undo, redo, the result, and saving to a file.
#include "Game.h"
#include "../joe/Queue.h"
#include <fstream>

// two moves are the same if they visit the same squares in the same order
static bool sameMove(Move a, Move b) {
    if (a.path.getSize() != b.path.getSize()) return false;
    for (std::size_t i = 0; i < a.path.getSize(); i++) {
        if (a.path.elemAt(i).row != b.path.elemAt(i).row) return false;
        if (a.path.elemAt(i).col != b.path.elemAt(i).col) return false;
    }
    return true;
}

// a game object is always ready to play
Game::Game() {
    newGame();
}

// starting position, red moves first, nothing to undo or redo
void Game::newGame() {
    board.reset();
    current = Player::Red;
    quietMoves = 0;
    history.clear();
    undone.clear();
    refreshLegalMoves();
}

// the same as a new game, but with a given board and first player
void Game::setPosition(const Board& b, Player first) {
    board = b;
    current = first;
    quietMoves = 0;
    history.clear();
    undone.clear();
    refreshLegalMoves();
}

// whose turn it is
Player Game::currentPlayer() const {
    return current;
}

// the board, for reading only
const Board& Game::getBoard() const {
    return board;
}

// a copy, so nobody can change the real list
joe::DoublyLinkedList<Move> Game::getLegalMoves() const {
    return legal;
}

// empties a copy of the undo stack. the newest move comes off first, so adding
// each one at the head leaves the oldest move first in the list
joe::DoublyLinkedList<Move> Game::getMoveHistory() const {
    joe::DoublyLinkedList<Move> moves;
    joe::Stack<MoveRecord> copy = history;
    while (!copy.isEmpty()) {
        moves.addtoHead(copy.pop().move);
    }
    return moves;
}

// how many pieces a player still has
int Game::pieceCount(Player p) const {
    return board.countPieces(p);
}

// each side starts with 12 pieces, so the missing ones were captured
int Game::capturedCount(Player p) const {
    return 12 - pieceCount(p);
}

// plays a move if it is legal, and records how to undo it
bool Game::makeMove(Move move) {
    if (isGameOver()) return false;

    // step 1: find the move in the legal list. we play our own copy of it,
    // so a wrong list of captured pieces can never get in
    bool found = false;
    Move chosen;
    for (std::size_t i = 0; i < legal.getSize(); i++) {
        if (sameMove(legal.elemAt(i), move)) {
            chosen = legal.elemAt(i);
            found = true;
            break;
        }
    }
    if (!found) return false;

    // step 2: record everything undo will need, before the board changes
    MoveRecord rec;
    rec.move = chosen;
    rec.quietMovesBefore = quietMoves;
    Position start = chosen.path.front();
    Position end = chosen.path.back();
    rec.movedPiece = board.getPiece(start.row, start.col);
    for (std::size_t i = 0; i < chosen.captured.getSize(); i++) {
        Position sq = chosen.captured.elemAt(i);
        rec.capturedPieces.addtoTail(board.getPiece(sq.row, sq.col));
    }

    // step 3: lift the piece and remove the jumped pieces
    board.setPiece(start.row, start.col, Piece::Empty);
    for (std::size_t i = 0; i < chosen.captured.getSize(); i++) {
        Position sq = chosen.captured.elemAt(i);
        board.setPiece(sq.row, sq.col, Piece::Empty);
    }

    // step 4: put the piece down, as a king if it reached the last row
    Piece placed = rec.movedPiece;
    if (!isKing(placed) && MoveGenerator::isPromotionRow(current, end.row)) {
        placed = (current == Player::Red) ? Piece::RedKing : Piece::BlackKing;
        rec.promoted = true;
    }
    board.setPiece(end.row, end.col, placed);

    // step 5: a capture restarts the draw counter
    if (chosen.isCapture()) quietMoves = 0;
    else quietMoves++;

    // step 6: remember the move. after a new move the old redo moves make no sense any more
    history.push(rec);
    undone.clear();

    // step 7: now it is the other player's turn
    current = opponent(current);
    refreshLegalMoves();
    return true;
}

// takes back the last move
bool Game::undo() {
    // nothing to undo: do nothing, no crash
    if (history.isEmpty()) return false;

    // the last move played comes off the stack first. keep it, so redo can play it again
    MoveRecord rec = history.pop();
    undone.push(rec);
    Position start = rec.move.path.front();
    Position end = rec.move.path.back();

    // empty the landing square first, because a king can land where it started.
    // then put the original piece back: a new king turns into a man again
    board.setPiece(end.row, end.col, Piece::Empty);
    board.setPiece(start.row, start.col, rec.movedPiece);

    // bring back each jumped piece, man or king
    for (std::size_t i = 0; i < rec.move.captured.getSize(); i++) {
        Position sq = rec.move.captured.elemAt(i);
        board.setPiece(sq.row, sq.col, rec.capturedPieces.elemAt(i));
    }

    // the draw counter and the turn go back too
    quietMoves = rec.quietMovesBefore;
    current = opponent(current);
    refreshLegalMoves();
    return true;
}

// plays the last undone move again
bool Game::redo() {
    if (undone.isEmpty()) return false;

    // playing a move clears the redo stack, so keep a copy and put it back afterwards
    MoveRecord rec = undone.pop();
    joe::Stack<MoveRecord> rest = undone;
    bool played = makeMove(rec.move);
    undone = rest;
    return played;
}

// over when the player to move is stuck or has no pieces, or when it is a draw
bool Game::isGameOver() const {
    return legal.getSize() == 0 || isDraw();
}

// too many moves without a capture. a player who cannot move has lost, that is not a draw
bool Game::isDraw() const {
    return legal.getSize() > 0 && quietMoves >= DRAW_LIMIT;
}

// the player to move has lost, so the other one won
Player Game::getWinner() const {
    return opponent(current);
}

// writes a header, the number of moves, then one line per move with its squares.
// the board is not needed: playing the moves again gives the same board, turn and history
bool Game::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;

    // the stack gives the newest move first, so turn it around
    joe::Stack<MoveRecord> copy = history;
    joe::Stack<MoveRecord> reversed;
    while (!copy.isEmpty()) {
        reversed.push(copy.pop());
    }

    // the header tells load that this is really our file
    out << "CHECKERS1\n" << reversed.getSize() << "\n";
    while (!reversed.isEmpty()) {
        MoveRecord rec = reversed.pop();
        out << rec.move.path.getSize();
        for (std::size_t i = 0; i < rec.move.path.getSize(); i++) {
            out << " " << rec.move.path.elemAt(i).row << " " << rec.move.path.elemAt(i).col;
        }
        out << "\n";
    }
    return out.good();
}

// plays a saved file again. the current game changes only if the whole file is valid
bool Game::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    // step 1: check the header and the number of moves
    std::string header;
    int count;
    if (!(in >> header >> count)) return false;
    if (header != "CHECKERS1" || count < 0 || count > 10000) return false;

    // step 2: read every move into a queue, which keeps the order they were played in
    joe::Queue<Move> pending;
    for (int k = 0; k < count; k++) {
        int len;
        if (!(in >> len) || len < 2 || len > 40) return false;
        Move m;
        for (int j = 0; j < len; j++) {
            int r, c;
            if (!(in >> r >> c)) return false;
            m.path.addtoTail(Position{r, c});
        }
        pending.enqueue(m);
    }

    // anything after the last move means the file is damaged
    std::string extra;
    if (in >> extra) return false;

    // step 3: play the moves in a temporary game, which refuses any illegal move
    Game temp;
    while (!pending.isEmpty()) {
        if (!temp.makeMove(pending.dequeue())) return false;
    }

    // step 4: everything was valid, so take over the board, the turn and the undo history
    *this = temp;
    return true;
}

// finds the legal moves again for the player whose turn it is now
void Game::refreshLegalMoves() {
    legal = MoveGenerator::legalMoves(board, current);
}
