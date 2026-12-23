// the text version of the game: prints the board and reads commands from the keyboard.
#include <iostream>
#include <string>
#include "../game/Game.h"

// prints one move, for example (5,2) -> (3,4) -> (1,6) captures 2.
// it takes a copy because reading an element of the list is not const
static void printMove(Move m) {
    for (std::size_t i = 0; i < m.path.getSize(); i++) {
        std::cout << "(" << m.path.elemAt(i).row << "," << m.path.elemAt(i).col << ")";
        if (i + 1 < m.path.getSize()) std::cout << " -> ";
    }
    if (m.isCapture()) std::cout << "   captures " << m.captured.getSize();
}

// true if the text is 1 to 6 digits and nothing else, so turning it into a number is safe
static bool isNumber(const std::string& s) {
    if (s.empty() || s.size() > 6) return false;
    for (std::size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// one round of the loop: show the game, read a command, do it
int main() {
    Game game;
    std::string line;

    while (true) {
        std::cout << "\n";
        game.getBoard().print();
        std::cout << "Red: " << game.pieceCount(Player::Red)
                  << "   Black: " << game.pieceCount(Player::Black) << "\n";

        // show the result, or the numbered list of legal moves
        joe::DoublyLinkedList<Move> moves = game.getLegalMoves();

        if (game.isDraw()) {
            std::cout << "DRAW: " << Game::DRAW_LIMIT << " moves without a capture.\n";
        } else if (game.isGameOver()) {
            std::cout << "GAME OVER. Winner: "
                      << (game.getWinner() == Player::Red ? "Red" : "Black") << "\n";
        } else {
            std::cout << (game.currentPlayer() == Player::Red ? "Red" : "Black")
                      << " to move. Legal moves:\n";
            for (std::size_t i = 0; i < moves.getSize(); i++) {
                std::cout << "  " << (i + 1) << ") ";
                printMove(moves.elemAt(i));
                std::cout << "\n";
            }
        }
        std::cout << "Type a move number, u = undo, n = new game, s = save, l = load, q = quit\n> ";

        // input closed: leave quietly
        if (!std::getline(std::cin, line)) break;

        if (line == "q") {
            break;
        } else if (line == "n") {
            game.newGame();
        } else if (line == "u") {
            if (!game.undo()) std::cout << "Nothing to undo.\n";
        } else if (line == "s") {
            std::cout << (game.saveToFile("game.txt") ? "Saved.\n" : "Save failed.\n");
        } else if (line == "l") {
            std::cout << (game.loadFromFile("game.txt") ? "Loaded.\n" : "Load failed.\n");
        } else if (isNumber(line)) {
            std::size_t choice = static_cast<std::size_t>(std::stoi(line));
            if (choice >= 1 && choice <= moves.getSize()) {
                game.makeMove(moves.elemAt(choice - 1));
            } else {
                std::cout << "No such move.\n";
            }
        } else {
            std::cout << "Unknown command.\n";
        }
    }
    return 0;
}
