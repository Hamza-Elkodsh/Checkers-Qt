// tests of single jumps and of the forced capture rule.
#include <iostream>
#include <stdexcept>
#include "test_utils.h"
#include "test_helpers.h"

// true if a move goes from the first square to the second and jumps only the piece on the third
bool hasCapture(MoveList& moves, int fr, int fc, int tr, int tc, int cr, int cc) {
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Move& m = moves.elemAt(i);
        if (m.path.getSize() == 2 && m.captured.getSize() == 1) {
            Position s = m.path.front();
            Position e = m.path.back();
            Position x = m.captured.front();
            if (s.row == fr && s.col == fc && e.row == tr && e.col == tc && x.row == cr &&
                x.col == cc)
                return true;
        }
    }
    return false;
}

void test_red_man_captures_black_man() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasCapture(moves, 5, 2, 3, 4, 4, 3));
    CHECK(moves.elemAt(0).isCapture());
}

void test_man_can_capture_in_both_forward_directions() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 1, Piece::Black);
    b.setPiece(4, 3, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 2);
    CHECK(hasCapture(moves, 5, 2, 3, 0, 4, 1));
    CHECK(hasCapture(moves, 5, 2, 3, 4, 4, 3));
}

void test_cannot_jump_own_piece() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Red);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 0);
}

void test_cannot_jump_if_landing_is_occupied() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(3, 4, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 0);
}

void test_cannot_jump_off_the_board() {
    Board b = emptyBoard();
    b.setPiece(4, 1, Piece::Red);
    b.setPiece(3, 0, Piece::Black);    // landing would be (2,-1): off the board
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 4, 1, moves);
    CHECK(moves.getSize() == 0);
}

void test_man_cannot_capture_backward() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::Red);
    b.setPiece(5, 2, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 0);
}

void test_king_captures_backward() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::RedKing);
    b.setPiece(5, 2, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasCapture(moves, 4, 3, 6, 1, 5, 2));
}

void test_king_captures_in_two_directions() {
    Board b = emptyBoard();
    b.setPiece(4, 3, Piece::RedKing);
    b.setPiece(3, 2, Piece::Black);
    b.setPiece(5, 4, Piece::Black);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 4, 3, moves);
    CHECK(moves.getSize() == 2);
    CHECK(hasCapture(moves, 4, 3, 2, 1, 3, 2));
    CHECK(hasCapture(moves, 4, 3, 6, 5, 5, 4));
}

void test_black_man_captures_downward() {
    Board b = emptyBoard();
    b.setPiece(3, 2, Piece::Black);
    b.setPiece(4, 3, Piece::Red);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 3, 2, moves);
    CHECK(moves.getSize() == 1);
    CHECK(hasCapture(moves, 3, 2, 5, 4, 4, 3));
}

void test_a_king_can_be_captured() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::BlackKing);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 1);
}

void test_no_enemy_nearby_means_no_capture() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    MoveList moves;
    MoveGenerator::addCaptureMoves(b, 5, 2, moves);
    CHECK(moves.getSize() == 0);
}

void test_legal_moves_at_start_has_seven_simple_moves() {
    Board b;
    MoveList moves = MoveGenerator::legalMoves(b, Player::Red);
    CHECK(moves.getSize() == 7);
    for (std::size_t i = 0; i < moves.getSize(); i++) CHECK(!moves.elemAt(i).isCapture());
}

void test_forced_capture_hides_simple_moves() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(7, 0, Piece::Red);    // this piece has a free simple move
    b.setPiece(4, 3, Piece::Black);
    MoveList moves = MoveGenerator::legalMoves(b, Player::Red);
    CHECK(moves.getSize() == 1);    // only the capture is legal
    CHECK(moves.elemAt(0).isCapture());
    CHECK(!hasMoveTo(moves, 4, 1));    // the plain step is refused
    CHECK(!hasMoveTo(moves, 6, 1));
}

void test_simple_moves_returned_when_no_capture_exists() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(0, 1, Piece::Black);
    MoveList moves = MoveGenerator::legalMoves(b, Player::Red);
    CHECK(moves.getSize() == 2);
}

void test_several_captures_are_all_offered() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    b.setPiece(4, 3, Piece::Black);
    b.setPiece(5, 6, Piece::Red);
    b.setPiece(4, 5, Piece::Black);
    MoveList moves = MoveGenerator::legalMoves(b, Player::Red);
    CHECK(moves.getSize() == 2);    // the player may choose which capture
    CHECK(moves.elemAt(0).isCapture());
    CHECK(moves.elemAt(1).isCapture());
}

void test_no_pieces_means_no_moves() {
    Board b = emptyBoard();
    b.setPiece(0, 1, Piece::Red);    // red man on the far row, blocked forever
    MoveList moves = MoveGenerator::legalMoves(b, Player::Black);
    CHECK(moves.getSize() == 0);    // black has no pieces at all
}

void test_blocked_player_has_no_moves() {
    Board b = emptyBoard();
    b.setPiece(7, 0, Piece::Black);    // black man on its last row cannot move down
    MoveList moves = MoveGenerator::legalMoves(b, Player::Black);
    CHECK(moves.getSize() == 0);
}

void test_only_the_current_players_pieces_move() {
    Board b = emptyBoard();
    b.setPiece(5, 2, Piece::Red);
    MoveList moves = MoveGenerator::legalMoves(b, Player::Black);
    CHECK(moves.getSize() == 0);
}

int main() {
    test_red_man_captures_black_man();
    test_man_can_capture_in_both_forward_directions();
    test_cannot_jump_own_piece();
    test_cannot_jump_if_landing_is_occupied();
    test_cannot_jump_off_the_board();
    test_man_cannot_capture_backward();
    test_king_captures_backward();
    test_king_captures_in_two_directions();
    test_black_man_captures_downward();
    test_a_king_can_be_captured();
    test_no_enemy_nearby_means_no_capture();
    test_legal_moves_at_start_has_seven_simple_moves();
    test_forced_capture_hides_simple_moves();
    test_simple_moves_returned_when_no_capture_exists();
    test_several_captures_are_all_offered();
    test_no_pieces_means_no_moves();
    test_blocked_player_has_no_moves();
    test_only_the_current_players_pieces_move();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
