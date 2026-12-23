// tests of the board and the piece helpers.
#include <iostream>
#include <stdexcept>
#include "test_utils.h"
#include "../game/Board.h"

void test_piece_helpers() {
    CHECK(isKing(Piece::RedKing));
    CHECK(isKing(Piece::BlackKing));
    CHECK(!isKing(Piece::Red));
    CHECK(!isKing(Piece::Empty));
    CHECK(belongsTo(Piece::Red, Player::Red));
    CHECK(belongsTo(Piece::RedKing, Player::Red));
    CHECK(!belongsTo(Piece::Black, Player::Red));
    CHECK(belongsTo(Piece::BlackKing, Player::Black));
    CHECK(!belongsTo(Piece::Empty, Player::Red));
    CHECK(!belongsTo(Piece::Empty, Player::Black));
    CHECK(opponent(Player::Red) == Player::Black);
    CHECK(opponent(Player::Black) == Player::Red);
}

void test_inBounds() {
    CHECK(Board::inBounds(0, 0));
    CHECK(Board::inBounds(7, 7));
    CHECK(!Board::inBounds(-1, 0));
    CHECK(!Board::inBounds(0, 8));
    CHECK(!Board::inBounds(8, 3));
}

void test_isDarkSquare() {
    CHECK(Board::isDarkSquare(0, 1));
    CHECK(!Board::isDarkSquare(0, 0));
    CHECK(Board::isDarkSquare(7, 0));
    CHECK(!Board::isDarkSquare(7, 7));
}

void test_setup_counts() {
    Board b;
    CHECK(b.countPieces(Player::Red) == 12);
    CHECK(b.countPieces(Player::Black) == 12);
}

void test_setup_positions() {
    Board b;
    CHECK(b.getPiece(0, 1) == Piece::Black);
    CHECK(b.getPiece(1, 0) == Piece::Black);
    CHECK(b.getPiece(2, 7) == Piece::Black);
    CHECK(b.getPiece(5, 0) == Piece::Red);
    CHECK(b.getPiece(6, 7) == Piece::Red);
    CHECK(b.getPiece(7, 6) == Piece::Red);
    CHECK(b.getPiece(0, 0) == Piece::Empty);
    CHECK(b.getPiece(7, 7) == Piece::Empty);
}

void test_middle_rows_empty() {
    Board b;
    for (int r = 3; r <= 4; r++)
        for (int c = 0; c < 8; c++) CHECK(b.getPiece(r, c) == Piece::Empty);
}

void test_no_pieces_on_light_squares() {
    Board b;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (!Board::isDarkSquare(r, c)) CHECK(b.getPiece(r, c) == Piece::Empty);
}

void test_set_and_get() {
    Board b;
    b.setPiece(3, 2, Piece::RedKing);
    CHECK(b.getPiece(3, 2) == Piece::RedKing);
    CHECK(b.countPieces(Player::Red) == 13);
    b.setPiece(3, 2, Piece::Empty);
    CHECK(b.countPieces(Player::Red) == 12);
}

void test_out_of_range_throws() {
    Board b;
    CHECK_THROWS(b.getPiece(-1, 0), std::out_of_range);
    CHECK_THROWS(b.getPiece(0, 8), std::out_of_range);
    CHECK_THROWS(b.setPiece(8, 8, Piece::Red), std::out_of_range);
}

void test_reset_restores_start() {
    Board b;
    b.setPiece(0, 1, Piece::Empty);
    b.setPiece(4, 3, Piece::BlackKing);
    b.reset();
    CHECK(b.getPiece(0, 1) == Piece::Black);
    CHECK(b.getPiece(4, 3) == Piece::Empty);
    CHECK(b.countPieces(Player::Black) == 12);
}

int main() {
    test_piece_helpers();
    test_inBounds();
    test_isDarkSquare();
    test_setup_counts();
    test_setup_positions();
    test_middle_rows_empty();
    test_no_pieces_on_light_squares();
    test_set_and_get();
    test_out_of_range_throws();
    test_reset_restores_start();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
