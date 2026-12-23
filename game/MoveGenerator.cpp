// finds the legal moves: simple steps, jumps and multi-jumps.
#include "MoveGenerator.h"

// one diagonal step to an empty square. men only go forward, kings go both ways
void MoveGenerator::addSimpleMoves(const Board& board, int row, int col,
                                   joe::DoublyLinkedList<Move>& out) {
    Piece piece = board.getPiece(row, col);
    if (piece == Piece::Empty) {
        return;
    }

    // red moves up the board (row gets smaller), black moves down
    int forward = belongsTo(piece, Player::Red) ? -1 : +1;
    int rowSteps[2] = {forward, -forward};
    int numRowSteps = isKing(piece) ? 2 : 1;
    for (int i = 0; i < numRowSteps; i++) {
        for (int colStep = -1; colStep <= 1; colStep += 2) {
            int newRow = row + rowSteps[i];
            int newCol = col + colStep;
            if (Board::inBounds(newRow, newCol) && board.getPiece(newRow, newCol) == Piece::Empty) {
                Move move;
                Position pbef{row, col};
                Position paft{newRow, newCol};
                move.path.addtoTail(pbef);
                move.path.addtoTail(paft);
                out.addtoTail(move);
            }
        }
    }
}

// starts the search for jumps from one square
void MoveGenerator::addCaptureMoves(const Board& board, int row, int col,
                                    joe::DoublyLinkedList<Move>& out) {
    Piece piece = board.getPiece(row, col);
    if (piece == Piece::Empty) return;
    Player owner = belongsTo(piece, Player::Red) ? Player::Red : Player::Black;

    // search on a copy, so the real board never changes.
    // the piece is lifted off, because a king may pass over its own start square
    Board work = board;
    work.setPiece(row, col, Piece::Empty);

    // the move that is being built, it begins on the start square
    Move current;
    current.path.addtoTail(Position{row, col});
    findJumps(work, piece, owner, row, col, current, out);
}

// collects the moves of every piece of the player
joe::DoublyLinkedList<Move> MoveGenerator::legalMoves(const Board& board, Player player) {
    joe::DoublyLinkedList<Move> simples;
    joe::DoublyLinkedList<Move> captures;

    // look at every square and keep simple moves and captures apart
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (belongsTo(board.getPiece(r, c), player)) {
                addSimpleMoves(board, r, c, simples);
                addCaptureMoves(board, r, c, captures);
            }
        }
    }

    // forced capture: simple moves are not allowed when any capture exists
    if (captures.getSize() > 0) {
        return captures;
    } else {
        return simples;
    }
}

// red men are crowned on the top row, black men on the bottom row
bool MoveGenerator::isPromotionRow(Player owner, int row) {
    return owner == Player::Red ? row == 0 : row == 7;
}

// depth-first search: tries every jump from this square and continues from where it lands
void MoveGenerator::findJumps(const Board& board, Piece piece, Player owner, int row, int col,
                              Move& current, joe::DoublyLinkedList<Move>& out) {
    bool foundJump = false;

    // men only jump forward, kings jump both ways
    int forward = belongsTo(piece, Player::Red) ? -1 : +1;
    int rowSteps[2] = {forward, -forward};
    int numRowSteps = isKing(piece) ? 2 : 1;

    for (int i = 0; i < numRowSteps; i++) {
        for (int colStep = -1; colStep <= 1; colStep += 2) {
            int midRow = row + rowSteps[i];
            int midCol = col + colStep;
            int landRow = row + 2 * rowSteps[i];
            int landCol = col + 2 * colStep;

            // a jump needs an enemy piece next to us and an empty square right behind it
            if (Board::inBounds(landRow, landCol) &&
                belongsTo(board.getPiece(midRow, midCol), opponent(owner)) &&
                board.getPiece(landRow, landCol) == Piece::Empty) {
                foundJump = true;

                // step 1: add this jump to the move
                current.path.addtoTail(Position{landRow, landCol});
                current.captured.addtoTail(Position{midRow, midCol});

                // step 2: a man that reaches the last row is crowned and the turn ends.
                // otherwise remove the jumped piece on a copy and look for more jumps
                if (!isKing(piece) && isPromotionRow(owner, landRow)) {
                    out.addtoTail(current);
                } else {
                    Board next = board;
                    next.setPiece(midRow, midCol, Piece::Empty);
                    findJumps(next, piece, owner, landRow, landCol, current, out);
                }

                // step 3: backtrack. take this jump off again, so the next diagonal starts clean
                current.path.removefromTail();
                current.captured.removefromTail();
            }
        }
    }

    // no further jump from here: the move is complete, so save a copy of it
    if (!foundJump && current.captured.getSize() > 0) {
        out.addtoTail(current);
    }
}
