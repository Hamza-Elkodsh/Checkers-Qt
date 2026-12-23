// shows a game again, move by move, on its own board.
// the real game is never changed, so stopping a replay needs no clean-up.
#pragma once
#include <string>
#include "Game.h"
#include "../joe/Queue.h"

class Replay {
public:
    // false if no move was played yet
    bool start(const Game& source);

    // false if the file is missing or damaged
    bool startFromFile(const std::string& filename);

    // plays one more move, false at the end
    bool next();
    std::size_t movesLeft() const;

    // the board to draw while replaying
    const Game& getGame() const;

private:
    Game game;

    // the moves not shown yet. a queue keeps them in the order they were played
    joe::Queue<Move> pending;
};
