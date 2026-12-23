// replaying a game: the moves wait in a queue and are played one at a time.
#include "Replay.h"

// puts every move of the game in the queue, oldest first, and begins with a new board
bool Replay::start(const Game& source) {
    joe::DoublyLinkedList<Move> moves = source.getMoveHistory();
    if (moves.isEmpty()) return false;

    game.newGame();
    pending.clear();
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        pending.enqueue(moves.elemAt(i));
    }
    return true;
}

// loads the file into a separate game first, so a bad file changes nothing
bool Replay::startFromFile(const std::string& filename) {
    Game loaded;
    if (!loaded.loadFromFile(filename)) return false;
    return start(loaded);
}

// takes the oldest waiting move out of the queue and plays it on the replay board
bool Replay::next() {
    if (pending.isEmpty()) return false;
    return game.makeMove(pending.dequeue());
}

// how many moves are still waiting
std::size_t Replay::movesLeft() const {
    return pending.getSize();
}

// the game as far as it was replayed
const Game& Replay::getGame() const {
    return game;
}
