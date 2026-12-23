// tests of the computer opponent.
#include <iostream>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/Game.h"
#include "../game/ComputerPlayer.h"

// both computers play a whole game: every move they choose must be legal
void test_computer_always_plays_legal_moves() {
    Game g;
    while (!g.isGameOver()) {
        Move m = g.currentPlayer() == Player::Red ? ComputerPlayer::randomMove(g)
                                                  : ComputerPlayer::bestMove(g, 3);
        bool legal = g.makeMove(m);
        CHECK(legal);
        if (!legal) return;
    }
    CHECK(g.isGameOver());
}

void test_choosing_does_not_change_the_game() {
    Game g;
    Board before = g.getBoard();
    ComputerPlayer::bestMove(g, 3);
    ComputerPlayer::randomMove(g);
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Red);
}

void test_hard_takes_two_pieces_instead_of_one() {
    Board b = emptyBoard();
    b.setPiece(5, 0, Piece::Red);    // can take 1 piece
    b.setPiece(4, 1, Piece::Black);
    b.setPiece(6, 5, Piece::Red);    // can take 2 pieces
    b.setPiece(5, 4, Piece::Black);
    b.setPiece(3, 4, Piece::Black);
    b.setPiece(0, 7, Piece::Black);
    Game g;
    g.setPosition(b, Player::Red);
    CHECK(ComputerPlayer::bestMove(g, 1).captured.getSize() == 2);
}

void test_hard_does_not_give_a_piece_away() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(7, 6, Piece::Red);
    b.setPiece(3, 4, Piece::Black);    // would take a piece that steps to (4,3)
    Game g;
    g.setPosition(b, Player::Red);
    Move m = ComputerPlayer::bestMove(g, 2);
    CHECK(!(m.path.back().row == 4 && m.path.back().col == 3));
}

void test_hard_takes_the_win() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    Game g;
    g.setPosition(b, Player::Red);
    CHECK(g.makeMove(ComputerPlayer::bestMove(g, 4)));
    CHECK(g.isGameOver());
    CHECK(g.getWinner() == Player::Red);
}

void test_no_legal_moves() {
    Game g;
    g.setPosition(emptyBoard(), Player::Red);
    CHECK(ComputerPlayer::randomMove(g).path.isEmpty());
    CHECK(ComputerPlayer::bestMove(g, 4).path.isEmpty());
    CHECK(!g.makeMove(ComputerPlayer::bestMove(g, 4)));
}

int main() {
    test_computer_always_plays_legal_moves();
    test_choosing_does_not_change_the_game();
    test_hard_takes_two_pieces_instead_of_one();
    test_hard_does_not_give_a_piece_away();
    test_hard_takes_the_win();
    test_no_legal_moves();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
