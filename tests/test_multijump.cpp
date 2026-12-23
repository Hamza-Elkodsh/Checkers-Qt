// tests of multi-jumps and of promotion during a jump.
#include <iostream>
#include <stdexcept>
#include "test_utils.h"
#include "test_helpers.h"

void test_double_jump() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 1);    // only the complete sequence
    Move& m = moves.elemAt(0);
    CHECK(m.path.getSize() == 3);
    CHECK(m.captured.getSize() == 2);
    CHECK(m.path.elemAt(1).row == 3);
    CHECK(m.path.elemAt(1).col == 4);
    CHECK(m.path.elemAt(2).row == 1);
    CHECK(m.path.elemAt(2).col == 6);
    CHECK(m.captured.elemAt(0).row == 4);
    CHECK(m.captured.elemAt(1).row == 2);
}

void test_triple_jump() {
    Board b = emptyBoard();
    b.setPiece(7, 0, Piece::Red);
    b.setPiece(6, 1, Piece::Black);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 7, 0, moves);
    CHECK(moves.getSize() == 1);
    CHECK(moves.elemAt(0).path.getSize() == 4);
    CHECK(moves.elemAt(0).captured.getSize() == 3);
    CHECK(moves.elemAt(0).path.back().row == 1);
    CHECK(moves.elemAt(0).path.back().col == 6);
}

void test_branching_gives_two_complete_moves() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    b.setPiece(2, 3, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 2);
    CHECK(moves.elemAt(0).path.getSize() == 3);
    CHECK(moves.elemAt(1).path.getSize() == 3);
    CHECK(hasMoveTo(moves, 1, 6));
    CHECK(hasMoveTo(moves, 1, 2));
}

void test_original_board_is_unchanged() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(b.getPiece(5, 2) == Piece::Red);
    CHECK(b.getPiece(4, 3) == Piece::Black);
    CHECK(b.getPiece(2, 5) == Piece::Black);
    CHECK(b.getPiece(3, 4) == Piece::Empty);
    CHECK(b.getPiece(1, 6) == Piece::Empty);
}

void test_man_promotion_ends_the_turn() {
    Board b = emptyBoard();
    b.setPiece(2, 1, Piece::Red);
    b.setPiece(1, 2, Piece::Black);
    b.setPiece(1, 4, Piece::Black);    // a king could jump this too, a man must stop
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 2, 1, moves);
    CHECK(moves.getSize() == 1);
    CHECK(moves.elemAt(0).path.getSize() == 2);
    CHECK(moves.elemAt(0).captured.getSize() == 1);
    CHECK(moves.elemAt(0).path.back().row == 0);
    CHECK(moves.elemAt(0).path.back().col == 3);
}

void test_existing_king_keeps_jumping_on_the_far_row() {
    Board b = emptyBoard();
    b.setPiece(2, 1, Piece::RedKing);
    b.setPiece(1, 2, Piece::Black);
    b.setPiece(1, 4, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 2, 1, moves);
    CHECK(moves.getSize() == 1);
    CHECK(moves.elemAt(0).captured.getSize() == 2);
    CHECK(moves.elemAt(0).path.back().row == 2);
    CHECK(moves.elemAt(0).path.back().col == 5);
}

void test_black_man_promotion_ends_the_turn() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Black);
    b.setPiece(6, 3, Piece::Red);
    b.setPiece(6, 5, Piece::Red);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 1);
    CHECK(moves.elemAt(0).captured.getSize() == 1);
    CHECK(moves.elemAt(0).path.back().row == 7);
    CHECK(moves.elemAt(0).path.back().col == 4);
}

void test_king_circles_back_without_jumping_a_piece_twice() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::RedKing);
    b.setPiece(3, 4, Piece::Black);
    b.setPiece(3, 6, Piece::Black);
    b.setPiece(5, 6, Piece::Black);
    b.setPiece(5, 4, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 2);    // the loop in each of the two directions
    CHECK(moves.elemAt(0).captured.getSize() == 4);
    CHECK(moves.elemAt(1).captured.getSize() == 4);
    CHECK(moves.elemAt(0).path.getSize() == 5);
    CHECK(moves.elemAt(0).path.back().row == 4);    // back on the start square
    CHECK(moves.elemAt(0).path.back().col == 3);
}

void test_legal_moves_offers_only_complete_multijump() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(2, 5, Piece::Black);
    b.setPiece(7, 0, Piece::Red);    // has a simple move, which is now illegal
    MoveList moves = MoveGenerator::legalMoves(b, Player::Red);
    CHECK(moves.getSize() == 1);
    CHECK(moves.elemAt(0).captured.getSize() == 2);
}

int main() {
    test_double_jump();
    test_triple_jump();
    test_branching_gives_two_complete_moves();
    test_original_board_is_unchanged();
    test_man_promotion_ends_the_turn();
    test_existing_king_keeps_jumping_on_the_far_row();
    test_black_man_promotion_ends_the_turn();
    test_king_circles_back_without_jumping_a_piece_twice();
    test_legal_moves_offers_only_complete_multijump();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
