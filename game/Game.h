// one game of checkers: the board, whose turn it is, the move history and the result.
// it knows nothing about the screen, so the console and the gui both use it.
#pragma once
#include <string>
#include "Board.h"
#include "MoveGenerator.h"
#include "MoveRecord.h"
#include "../joe/Stack.h"

class Game {
public:
    // this many moves in a row without a capture is a draw
    static const int DRAW_LIMIT = 40;

    // ---------- starting ----------
    Game();
    void newGame();

    // starts from any position, used by the tests
    void setPosition(const Board& b, Player first);

    // ---------- reading the game ----------
    Player currentPlayer() const;
    const Board& getBoard() const;
    joe::DoublyLinkedList<Move> getLegalMoves() const;

    // every move played so far, oldest first
    joe::DoublyLinkedList<Move> getMoveHistory() const;
    int pieceCount(Player p) const;

    // how many pieces of this player were taken
    int capturedCount(Player p) const;

    // ---------- playing ----------
    // each one returns false, and changes nothing, if it is not possible
    bool makeMove(Move move);
    bool undo();
    bool redo();

    // ---------- the result ----------
    // somebody won, or it is a draw
    bool isGameOver() const;
    bool isDraw() const;

    // only has a meaning when the game is over and it is not a draw
    Player getWinner() const;

    // ---------- files ----------
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

private:
    Board board;
    Player current;

    // the legal moves of the current player, found again after every turn
    joe::DoublyLinkedList<Move> legal;

    // undo stack: the newest move is on top
    joe::Stack<MoveRecord> history;

    // redo stack: the moves that undo took back
    joe::Stack<MoveRecord> undone;

    // moves in a row, by both players together, without a capture
    int quietMoves;

    void refreshLegalMoves();
};
