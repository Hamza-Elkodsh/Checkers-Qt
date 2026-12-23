// tests of redo and of the captured piece counts.
#include <iostream>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/Game.h"

void test_redo_with_nothing_undone() {
    Game g;
    CHECK(!g.redo());
    g.makeMove(g.getLegalMoves().elemAt(0));
    CHECK(!g.redo());    // nothing was undone yet
    CHECK(g.currentPlayer() == Player::Black);
}

void test_undo_then_redo_gives_the_same_board() {
    Game g;
    for (int i = 0; i < 20; i++) CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));
    Board before = g.getBoard();
    for (int i = 0; i < 20; i++) CHECK(g.undo());
    for (int i = 0; i < 20; i++) CHECK(g.redo());
    CHECK(!g.redo());
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.getMoveHistory().getSize() == 20);
    for (int i = 0; i < 20; i++) CHECK(g.undo());    // undo still works after redo
    CHECK(sameBoard(Board(), g.getBoard()));
}

void test_new_move_clears_redo() {
    Game g;
    g.makeMove(g.getLegalMoves().elemAt(0));
    g.undo();
    CHECK(g.makeMove(g.getLegalMoves().elemAt(1)));    // a different move
    CHECK(!g.redo());
}

void test_illegal_move_and_new_game() {
    Game g;
    g.makeMove(g.getLegalMoves().elemAt(0));
    g.undo();
    CHECK(!g.makeMove(Move()));    // refused, so redo must survive
    CHECK(g.redo());
    g.undo();
    g.newGame();
    CHECK(!g.redo());
}

void test_captured_counts_follow_undo_and_redo() {
    Game g;
    CHECK(g.capturedCount(Player::Red) == 0);
    CHECK(g.capturedCount(Player::Black) == 0);
    while (g.capturedCount(Player::Red) + g.capturedCount(Player::Black) == 0)
        g.makeMove(g.getLegalMoves().elemAt(0));    // play until the first capture
    int red = g.capturedCount(Player::Red);
    int black = g.capturedCount(Player::Black);
    g.undo();
    CHECK(g.capturedCount(Player::Red) + g.capturedCount(Player::Black) == 0);
    g.redo();
    CHECK(g.capturedCount(Player::Red) == red);
    CHECK(g.capturedCount(Player::Black) == black);
    g.newGame();
    CHECK(g.capturedCount(Player::Red) + g.capturedCount(Player::Black) == 0);
}

int main() {
    test_redo_with_nothing_undone();
    test_undo_then_redo_gives_the_same_board();
    test_new_move_clears_redo();
    test_illegal_move_and_new_game();
    test_captured_counts_follow_undo_and_redo();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
