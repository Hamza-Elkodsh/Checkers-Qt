// tests of saving and loading, including damaged files.
#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/Game.h"

const std::string FILE_NAME = "test_save.txt";    // created and deleted by these tests

void writeFile(const std::string& text) {    // makes a save file by hand
    std::ofstream out(FILE_NAME);
    out << text;
}

// loading this text must fail and leave the running game exactly as it was
void checkRefused(const std::string& text) {
    writeFile(text);
    Game g;
    g.makeMove(g.getLegalMoves().elemAt(0));
    Board before = g.getBoard();
    CHECK(!g.loadFromFile(FILE_NAME));
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.currentPlayer() == Player::Black);
    CHECK(g.undo());    // the undo history is still there
}

void test_save_then_load_restores_everything() {
    Game g;
    for (int i = 0; i < 15; i++) CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));
    CHECK(g.saveToFile(FILE_NAME));

    Game loaded;
    CHECK(loaded.loadFromFile(FILE_NAME));
    CHECK(sameBoard(g.getBoard(), loaded.getBoard()));
    CHECK(g.currentPlayer() == loaded.currentPlayer());

    for (int i = 0; i < 15; i++) {    // undo both games side by side
        CHECK(g.undo());
        CHECK(loaded.undo());
        CHECK(sameBoard(g.getBoard(), loaded.getBoard()));
    }
    CHECK(!loaded.undo());
}

void test_save_and_load_a_new_game() {
    Game g;
    CHECK(g.saveToFile(FILE_NAME));
    Game loaded;
    loaded.makeMove(loaded.getLegalMoves().elemAt(0));
    CHECK(loaded.loadFromFile(FILE_NAME));
    CHECK(sameBoard(g.getBoard(), loaded.getBoard()));
    CHECK(!loaded.undo());
}

void test_missing_file() {
    Game g;
    CHECK(!g.loadFromFile("no_such_file.txt"));
    CHECK(g.getLegalMoves().getSize() == 7);
}

void test_corrupted_files_are_refused() {
    checkRefused("");                                   // empty
    checkRefused("HELLO\n0\n");                         // wrong header
    checkRefused("CHECKERS2\n1\n2 5 0 4 1\n");          // header of another version
    checkRefused("CHECKERS1\nabc\n");                   // the count is not a number
    checkRefused("CHECKERS1\n-1\n");                    // negative count
    checkRefused("CHECKERS1\n999999\n");                // far too many moves
    checkRefused("CHECKERS1\n1\n500 1 1\n");            // path far too long
    checkRefused("CHECKERS1\n2\n2 5 0 4 1\n");          // says 2 moves, has only 1
    checkRefused("CHECKERS1\n1\n2 5 x 4 1\n");          // letters instead of a number
    checkRefused("CHECKERS1\n1\n2 99 0 -4 1\n");        // squares outside the board
    checkRefused("CHECKERS1\n1\n2 5 0 3 2\n");          // illegal move
    checkRefused("CHECKERS1\n1\n2 5 0 4 1\njunk\n");    // extra text at the end
}

void test_load_a_handwritten_game() {
    writeFile("CHECKERS1\n1\n2 5 0 4 1\n");
    Game g;
    CHECK(g.loadFromFile(FILE_NAME));
    CHECK(g.getBoard().getPiece(4, 1) == Piece::Red);
    CHECK(g.getBoard().getPiece(5, 0) == Piece::Empty);
    CHECK(g.currentPlayer() == Player::Black);
}

int main() {
    test_save_then_load_restores_everything();
    test_save_and_load_a_new_game();
    test_missing_file();
    test_corrupted_files_are_refused();
    test_load_a_handwritten_game();
    std::remove(FILE_NAME.c_str());

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
