// tests of the replay.
#include <iostream>
#include <fstream>
#include <cstdio>
#include "test_utils.h"
#include "test_helpers.h"
#include "../game/Game.h"
#include "../game/Replay.h"

const char* FILE_NAME = "test_replay.txt";    // created and deleted by these tests

void playMoves(Game& g, int count) {
    for (int i = 0; i < count; i++) CHECK(g.makeMove(g.getLegalMoves().elemAt(0)));
}

void test_replay_needs_a_move() {
    Game g;
    Replay r;
    CHECK(!r.start(g));
    CHECK(!r.next());
    CHECK(r.movesLeft() == 0);
}

void test_replay_shows_every_board_in_order() {
    Game g;
    playMoves(g, 15);
    Replay r;
    CHECK(r.start(g));
    CHECK(r.movesLeft() == 15);

    Game check;    // plays the same moves next to the replay
    CHECK(sameBoard(check.getBoard(), r.getGame().getBoard()));
    for (int i = 0; i < 15; i++) {
        check.makeMove(check.getLegalMoves().elemAt(0));
        CHECK(r.next());
        CHECK(sameBoard(check.getBoard(), r.getGame().getBoard()));
    }
    CHECK(!r.next());    // the end
    CHECK(sameBoard(g.getBoard(), r.getGame().getBoard()));
}

void test_stopping_early_leaves_the_real_game_alone() {
    Game g;
    playMoves(g, 10);
    Board before = g.getBoard();
    Replay r;
    r.start(g);
    r.next();
    CHECK(sameBoard(before, g.getBoard()));
    CHECK(g.getMoveHistory().getSize() == 10);
    CHECK(r.start(g));    // starting again begins from move 1
    CHECK(r.movesLeft() == 10);
}

void test_replay_from_a_file() {
    Game g;
    playMoves(g, 12);
    CHECK(g.saveToFile(FILE_NAME));
    Replay r;
    CHECK(r.startFromFile(FILE_NAME));
    while (r.next()) {
    }
    CHECK(sameBoard(g.getBoard(), r.getGame().getBoard()));
}

void test_missing_or_damaged_file() {
    Game g;
    playMoves(g, 3);
    Replay r;
    r.start(g);
    CHECK(!r.startFromFile("no_such_file.txt"));
    std::ofstream out(FILE_NAME);
    out << "CHECKERS1\n2\n2 5 0 4 1\n";    // says 2 moves, has only 1
    out.close();
    CHECK(!r.startFromFile(FILE_NAME));
    CHECK(r.movesLeft() == 3);    // the replay that was running is unchanged
}

int main() {
    test_replay_needs_a_move();
    test_replay_shows_every_board_in_order();
    test_stopping_early_leaves_the_real_game_alone();
    test_replay_from_a_file();
    test_missing_or_damaged_file();

    std::remove(FILE_NAME);
    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
