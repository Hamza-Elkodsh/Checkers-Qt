// tests of playing, winning, undo, the draw rule and the move history.
#include <iostream>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/Game.h"

Move stepMove(int fr, int fc, int tr, int tc) {    // builds a plain move by hand
    Move m;
    m.path.addtoTail(Position{fr, fc});
    m.path.addtoTail(Position{tr, tc});
    return m;
}

void test_new_game_state() {
    Game g;
    CHECK(g.currentPlayer() == Player::Red);
    CHECK(g.getLegalMoves().getSize() == 7);
    CHECK(!g.isGameOver());
    CHECK(g.pieceCount(Player::Red) == 12);
    CHECK(g.pieceCount(Player::Black) == 12);
}

void test_simple_move_changes_board_and_turn() {
    Game g;
    CHECK(g.makeMove(stepMove(5, 0, 4, 1)));
    CHECK(g.getBoard().getPiece(5, 0) == Piece::Empty);
    CHECK(g.getBoard().getPiece(4, 1) == Piece::Red);
    CHECK(g.currentPlayer() == Player::Black);
}

void test_illegal_move_is_rejected() {
    Game g;
    Board before = g.getBoard();
    CHECK(!g.makeMove(stepMove(5, 0, 3, 2)));    // not a legal step
    CHECK(!g.makeMove(stepMove(0, 1, 1, 0)));    // black piece on red's turn
    CHECK(!g.makeMove(stepMove(3, 3, 2, 2)));    // empty square
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Red);
}

void test_capture_removes_the_piece() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(0, 1, Piece::Black);
    g.setPosition(b, Player::Red);
    MoveList moves = g.getLegalMoves();
    CHECK(moves.getSize() == 1);
    CHECK(g.makeMove(moves.elemAt(0)));
    CHECK(g.getBoard().getPiece(4, 3) == Piece::Empty);
    CHECK(g.getBoard().getPiece(3, 4) == Piece::Red);
    CHECK(g.pieceCount(Player::Black) == 1);
}

void test_simple_move_refused_when_capture_exists() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    g.setPosition(b, Player::Red);
    CHECK(!g.makeMove(stepMove(5, 2, 4, 1)));
}

void test_promotion_makes_a_king() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(1, 2, Piece::Red);
    b.setPiece(3, 2, Piece::Black);
    g.setPosition(b, Player::Red);
    CHECK(g.makeMove(stepMove(1, 2, 0, 1)));
    CHECK(g.getBoard().getPiece(0, 1) == Piece::RedKing);
}

void test_win_by_capturing_every_piece() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    g.setPosition(b, Player::Red);
    CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));
    CHECK(g.isGameOver());
    CHECK(g.getWinner() == Player::Red);
    CHECK(!g.makeMove(stepMove(3, 4, 2, 3)));    // moves are blocked after the end
}

void test_win_by_blocking() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(7, 0, Piece::Black);    // a black man on row 7 cannot move
    g.setPosition(b, Player::Red);
    CHECK(g.makeMove(stepMove(5, 2, 4, 1)));
    CHECK(g.isGameOver());
    CHECK(g.getWinner() == Player::Red);
}

void test_undo_at_start_does_nothing() {
    Game g;
    Board before = g.getBoard();
    CHECK(!g.undo());
    CHECK(!g.undo());
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Red);
}

void test_undo_a_simple_move() {
    Game g;
    Board before = g.getBoard();
    g.makeMove(stepMove(5, 0, 4, 1));
    CHECK(g.undo());
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Red);
    CHECK(g.getLegalMoves().getSize() == 7);
}

void test_undo_restores_a_captured_king() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::BlackKing);
    b.setPiece(0, 1, Piece::Black);
    g.setPosition(b, Player::Red);
    g.makeMove(g.getLegalMoves().elemAt(0));
    CHECK(g.undo());
    CHECK(g.getBoard().getPiece(4, 3) == Piece::BlackKing);
    CHECK(g.getBoard().getPiece(5, 2) == Piece::Red);
    CHECK(g.getBoard().getPiece(3, 4) == Piece::Empty);
    CHECK(g.currentPlayer() == Player::Red);
}

void test_undo_a_multi_jump() {    // a double jump that takes two pieces
    Game g;
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    b.setPiece(0, 1, Piece::Black);
    g.setPosition(b, Player::Red);
    Board before = g.getBoard();
    g.makeMove(g.getLegalMoves().elemAt(0));
    CHECK(g.pieceCount(Player::Black) == 1);
    CHECK(g.undo());
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.pieceCount(Player::Black) == 3);
}

void test_undo_a_promotion() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(1, 2, Piece::Red);
    b.setPiece(3, 2, Piece::Black);
    g.setPosition(b, Player::Red);
    g.makeMove(stepMove(1, 2, 0, 1));
    CHECK(g.undo());
    CHECK(g.getBoard().getPiece(1, 2) == Piece::Red);    // a man again, not a king
    CHECK(g.getBoard().getPiece(0, 1) == Piece::Empty);
}

void test_many_undos_back_to_the_start() {
    Game g;
    Board start = g.getBoard();
    for (int i = 0; i < 4; i++) CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));
    for (int i = 0; i < 4; i++) CHECK(g.undo());
    CHECK(!g.undo());
    CHECK(sameBoard(start, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Red);
}

void test_new_game_after_play_resets_everything() {
    Game g;
    g.makeMove(g.getLegalMoves().elemAt(0));
    g.newGame();
    CHECK(g.currentPlayer() == Player::Red);
    CHECK(!g.undo());
    CHECK(g.pieceCount(Player::Red) == 12);
}

// two kings far apart walk back and forth, so nobody ever captures
void playQuietMoves(Game& g, int count) {
    for (int i = 0; i < count; i++) {
        bool back = (i / 2) % 2 == 1;
        if (i % 2 == 0) CHECK(g.makeMove(back ? stepMove(6, 1, 7, 0) : stepMove(7, 0, 6, 1)));
        else CHECK(g.makeMove(back ? stepMove(1, 6, 0, 7) : stepMove(0, 7, 1, 6)));
    }
}

void test_draw_after_40_quiet_moves_and_undo() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(7, 0, Piece::RedKing);
    b.setPiece(0, 7, Piece::BlackKing);
    g.setPosition(b, Player::Red);
    playQuietMoves(g, 39);
    CHECK(!g.isDraw());
    CHECK(!g.isGameOver());
    CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));    // move number 40
    CHECK(g.isDraw());
    CHECK(g.isGameOver());
    CHECK(!g.makeMove(g.getLegalMoves().elemAt(0)));    // the game is over
    CHECK(g.undo());                                    // back to 39: not a draw any more
    CHECK(!g.isDraw());
    CHECK(!g.isGameOver());
    g.newGame();
    CHECK(!g.isDraw());
}

void test_capture_restarts_the_draw_counter() {
    Game g;
    Board b = emptyBoard();
    b.setPiece(7, 0, Piece::RedKing);
    b.setPiece(0, 7, Piece::BlackKing);
    b.setPiece(5, 6, Piece::Red);
    b.setPiece(3, 6, Piece::Black);
    g.setPosition(b, Player::Red);
    playQuietMoves(g, 38);
    CHECK(g.makeMove(stepMove(5, 6, 4, 5)));    // quiet move 39
    CHECK(g.makeMove(stepMove(3, 6, 5, 4)));    // move 40 is a capture
    CHECK(!g.isDraw());
    CHECK(g.undo());
    CHECK(g.makeMove(stepMove(3, 6, 5, 4)));
    CHECK(!g.isGameOver());
}

void test_move_history_is_oldest_first() {
    Game g;
    CHECK(g.getMoveHistory().isEmpty());
    g.makeMove(stepMove(5, 0, 4, 1));
    g.makeMove(stepMove(2, 1, 3, 0));
    joe::DoublyLinkedList<Move> moves = g.getMoveHistory();
    CHECK(moves.getSize() == 2);
    CHECK(moves.elemAt(0).path.front().row == 5);
    CHECK(moves.elemAt(1).path.front().row == 2);
    g.undo();
    CHECK(g.getMoveHistory().getSize() == 1);    // reading the history did not change it
}

int main() {
    test_new_game_state();
    test_simple_move_changes_board_and_turn();
    test_illegal_move_is_rejected();
    test_capture_removes_the_piece();
    test_simple_move_refused_when_capture_exists();
    test_promotion_makes_a_king();
    test_win_by_capturing_every_piece();
    test_win_by_blocking();
    test_undo_at_start_does_nothing();
    test_undo_a_simple_move();
    test_undo_restores_a_captured_king();
    test_undo_a_multi_jump();
    test_undo_a_promotion();
    test_many_undos_back_to_the_start();
    test_new_game_after_play_resets_everything();
    test_draw_after_40_quiet_moves_and_undo();
    test_capture_restarts_the_draw_counter();
    test_move_history_is_oldest_first();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
