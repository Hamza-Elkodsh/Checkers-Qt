// tests of simple moves.
#include <iostream>
#include <stdexcept>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/MoveGenerator.h"

void test_empty_square_has_no_moves() {
    Board b = emptyBoard();
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 0);
}

void test_red_man_in_the_middle() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 2);
    CHECK(hasMoveTo(moves, 3, 2));
    CHECK(hasMoveTo(moves, 3, 4));
}

void test_move_has_right_shape() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    Move& m = moves.elemAt(0);
    CHECK(m.path.getSize() == 2);
    CHECK(m.path.front().row == 4);
    CHECK(m.path.front().col == 3);
    CHECK(m.captured.getSize() == 0);
    CHECK(!m.isCapture());
}

void test_red_man_cannot_move_backward() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(!hasMoveTo(moves, 5, 2));
    CHECK(!hasMoveTo(moves, 5, 4));
}

void test_black_man_moves_down() {
    Board b = emptyBoard();
    b.setPiece(3, 2, Piece::Black);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 3, 2, moves);
    CHECK(moves.getSize() == 2);
    CHECK(hasMoveTo(moves, 4, 1));
    CHECK(hasMoveTo(moves, 4, 3));
}

void test_man_on_the_edge() {
    Board b = emptyBoard();
    b.setPiece(4, 0, Piece::Red);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 0, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasMoveTo(moves, 3, 1));
}

void test_man_on_the_far_row_has_no_moves() {
    Board b = emptyBoard();
    b.setPiece(0, 1, Piece::Red);    // nowhere to go, and must not crash
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 0, 1, moves);
    CHECK(moves.getSize() == 0);
}

void test_blocked_by_own_piece() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    b.setPiece(3, 2, Piece::Red);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasMoveTo(moves, 3, 4));
}

void test_blocked_by_enemy_piece_is_not_a_simple_move() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    b.setPiece(3, 2, Piece::Black);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 1);
    CHECK(!hasMoveTo(moves, 3, 2));
}

void test_king_moves_in_all_four_directions() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::RedKing);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 4);
    CHECK(hasMoveTo(moves, 3, 2));
    CHECK(hasMoveTo(moves, 3, 4));
    CHECK(hasMoveTo(moves, 5, 2));
    CHECK(hasMoveTo(moves, 5, 4));
}

void test_king_in_the_corner() {
    Board b = emptyBoard();
    b.setPiece(7, 0, Piece::RedKing);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 7, 0, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasMoveTo(moves, 6, 1));
}

void test_black_king_moves_in_all_four_directions() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::BlackKing);
    MoveList moves;
    MoveGenerator::addSimpleMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 4);
}

void test_red_at_start_has_seven_simple_moves() {
    Board b;    // standard starting position
    MoveList moves;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (belongsTo(b.getPiece(r, c), Player::Red))
                MoveGenerator::addSimpleMoves(b, r, c, moves);
    CHECK(moves.getSize() == 7);
}

void test_black_at_start_has_seven_simple_moves() {
    Board b;
    MoveList moves;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (belongsTo(b.getPiece(r, c), Player::Black))
                MoveGenerator::addSimpleMoves(b, r, c, moves);
    CHECK(moves.getSize() == 7);
}

int main() {
    test_empty_square_has_no_moves();
    test_red_man_in_the_middle();
    test_move_has_right_shape();
    test_red_man_cannot_move_backward();
    test_black_man_moves_down();
    test_man_on_the_edge();
    test_man_on_the_far_row_has_no_moves();
    test_blocked_by_own_piece();
    test_blocked_by_enemy_piece_is_not_a_simple_move();
    test_king_moves_in_all_four_directions();
    test_king_in_the_corner();
    test_black_king_moves_in_all_four_directions();
    test_red_at_start_has_seven_simple_moves();
    test_black_at_start_has_seven_simple_moves();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
