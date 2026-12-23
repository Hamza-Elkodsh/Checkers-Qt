// the bridge: turns clicks into game calls and game data into values qml can show.
#include "GameController.h"
#include <QCoreApplication>
#include <QFile>
#include <cstdlib>
#include <ctime>
#include <string>
#include <windows.h>
#include <mmsystem.h>

// a square as one number from 0 to 63
static int toIndex(Position p) {
    return p.row * 8 + p.col;
}

// true if the move lands on this square on its way, not counting the start and the end
static bool passesThrough(Move m, int index) {
    for (std::size_t i = 1; i + 1 < m.path.getSize(); i++)
        if (toIndex(m.path.elemAt(i)) == index) return true;
    return false;
}

// the save file sits next to the program, so it is found wherever the game is started from
static std::string saveFileName() {
    QString name = QCoreApplication::applicationDirPath() + "/checkers_save.txt";
    return name.toLocal8Bit().toStdString();
}

// seconds as minutes and seconds, for example 2:05
static QString timeText(int seconds) {
    QString text = QString::number(seconds / 60) + ":";
    if (seconds % 60 < 10) text += "0";
    return text + QString::number(seconds % 60);
}

// a new seed gives different random moves every time
GameController::GameController(QObject* parent) : QObject(parent) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

// the numbers are the values of the piece type: 0 empty, 1 red, 2 black, then the kings
QVariantList GameController::cells() const {
    QVariantList list;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            list.append(static_cast<int>(shown().getBoard().getPiece(r, c)));
        }
    }
    return list;
}

// the selected square
int GameController::selected() const {
    return selectedIndex;
}

// where the selected piece can land, empty if nothing is selected
QVariantList GameController::targets() const {
    QVariantList list;
    if (selectedIndex < 0) return list;

    // two paths lead to the clicked square: offer the squares that tell them apart
    if (pendingEnd >= 0) return middleChoices(pendingEnd);
    joe::DoublyLinkedList<Move> moves = game.getLegalMoves();
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Move& m = moves.elemAt(i);
        Position start = m.path.front();
        Position end = m.path.back();
        if (start.row * 8 + start.col == selectedIndex) {
            list.append(end.row * 8 + end.col);
        }
    }
    return list;
}

// true while a capture path must be picked
bool GameController::choosingPath() const {
    return pendingEnd >= 0;
}

// start of the suggested move
int GameController::hintFrom() const {
    return hintStart;
}

// end of the suggested move
int GameController::hintTo() const {
    return hintEnd;
}

// 1 for red, 2 for black
int GameController::turn() const {
    return shown().currentPlayer() == Player::Red ? 1 : 2;
}

// red pieces on the board
int GameController::redCount() const {
    return shown().pieceCount(Player::Red);
}

// black pieces on the board
int GameController::blackCount() const {
    return shown().pieceCount(Player::Black);
}

// red pieces taken by black
int GameController::redCaptured() const {
    return shown().capturedCount(Player::Red);
}

// black pieces taken by red
int GameController::blackCaptured() const {
    return shown().capturedCount(Player::Black);
}

// one line per move: number, player, squares, and x with the number of captured pieces.
// red always starts, so the odd moves are red
QStringList GameController::moveHistory() const {
    QStringList list;
    joe::DoublyLinkedList<Move> moves = shown().getMoveHistory();
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Move& m = moves.elemAt(i);
        QString line = QString::number(i + 1) + (i % 2 == 0 ? ". Red" : ". Black");
        for (std::size_t j = 0; j < m.path.getSize(); j++) {
            Position p = m.path.elemAt(j);
            line += " (" + QString::number(p.row) + "," + QString::number(p.col) + ")";
        }
        if (m.isCapture()) line += " x" + QString::number(m.captured.getSize());
        list.append(line);
    }
    return list;
}

// true when somebody won or it is a draw
bool GameController::gameOver() const {
    return shown().isGameOver();
}

// 1 red, 2 black, 0 draw
int GameController::winner() const {
    if (shown().isDraw()) return 0;
    return shown().getWinner() == Player::Red ? 1 : 2;
}

// 0 two players, 1 easy, 2 hard
int GameController::aiLevel() const {
    return level;
}

// true when the computer has to move
bool GameController::computerTurn() const {
    return !isReplaying && level > 0 && game.currentPlayer() == Player::Black && !game.isGameOver();
}

// thinking time of red
QString GameController::redTime() const {
    return timeText(redSeconds);
}

// thinking time of black
QString GameController::blackTime() const {
    return timeText(blackSeconds);
}

// true while a replay is on the screen
bool GameController::replaying() const {
    return isReplaying;
}

// moves of the replay that are not shown yet
int GameController::replayLeft() const {
    return static_cast<int>(replay.movesLeft());
}

// starts again and leaves a running replay
void GameController::newGame() {
    game.newGame();
    isReplaying = false;
    resetTime();
    clearSelection();
    emit boardChanged();
}

// the player clicked a square, or dropped a piece on it
void GameController::clickSquare(int index) {
    // ignore clicks outside the board, after the end, in a replay and on the computer's turn
    if (index < 0 || index > 63 || game.isGameOver()) return;
    if (isReplaying || computerTurn()) return;
    int row = index / 8;
    int col = index % 8;

    // 1. two capture paths lead to the same square and this click picks one of them
    if (pendingEnd >= 0) {
        if (middleChoices(pendingEnd).contains(index)) {
            joe::DoublyLinkedList<Move> moves = movesTo(pendingEnd);
            for (std::size_t i = 0; i < moves.getSize(); i++) {
                if (passesThrough(moves.elemAt(i), index)) {
                    playMove(moves.elemAt(i));
                    return;
                }
            }
        }

        // clicked somewhere else: cancel the choice
        pendingEnd = -1;
        emit selectionChanged();
    }

    // 2. a piece is selected and this is one of its destinations: play the move,
    // or ask for the path if there is more than one
    if (selectedIndex >= 0) {
        joe::DoublyLinkedList<Move> moves = movesTo(index);
        if (!moves.isEmpty()) {
            if (middleChoices(index).isEmpty()) {
                playMove(moves.front());
            } else {
                pendingEnd = index;
                emit selectionChanged();
            }
            return;
        }
    }

    // 3. otherwise select the clicked piece, if it belongs to the player and can move.
    // any other click does nothing
    if (belongsTo(game.getBoard().getPiece(row, col), game.currentPlayer())) {
        joe::DoublyLinkedList<Move> moves = game.getLegalMoves();
        for (std::size_t i = 0; i < moves.getSize(); i++) {
            Position start = moves.elemAt(i).path.front();
            if (start.row * 8 + start.col == index) {
                selectedIndex = index;
                emit selectionChanged();
                return;
            }
        }
    }
}

// against the computer it takes back two moves: the computer's and the player's
void GameController::undo() {
    if (isReplaying) return;
    if (game.undo()) {
        if (computerTurn()) game.undo();
        clearSelection();
        emit boardChanged();
    }
}

// against the computer it plays two moves again: the player's and the answer
void GameController::redo() {
    if (isReplaying) return;
    QVariantList before = cells();
    if (game.redo()) {
        // only the last of the two moves is animated
        QVariantList middle = cells();
        if (computerTurn() && game.redo()) before = middle;
        clearSelection();
        emit boardChanged();
        announceMove(before);
    }
}

// asks the hard computer what it would play here. nothing is played
void GameController::showHint() {
    if (isReplaying || game.isGameOver() || computerTurn()) return;
    Move m = ComputerPlayer::bestMove(game, AI_DEPTH);
    hintStart = toIndex(m.path.front());
    hintEnd = toIndex(m.path.back());
    emit selectionChanged();
}

// changes the opponent, also in the middle of a game
void GameController::setAiLevel(int newLevel) {
    level = newLevel;
    clearSelection();
    emit boardChanged();
}

// qml calls this a moment after the player's move, so the player sees that move first
void GameController::playComputerMove() {
    if (!computerTurn()) return;
    if (level == 1) playMove(ComputerPlayer::randomMove(game));
    else playMove(ComputerPlayer::bestMove(game, AI_DEPTH));
}

// writes the current game to the save file
bool GameController::saveGame() {
    return game.saveToFile(saveFileName());
}

// if the file is missing or damaged, the current game stays as it is
bool GameController::loadGame() {
    if (!game.loadFromFile(saveFileName())) return false;
    isReplaying = false;
    resetTime();
    clearSelection();
    emit boardChanged();
    return true;
}

// replays the current game
bool GameController::replayGame() {
    if (!replay.start(game)) return false;
    beginReplay();
    return true;
}

// replays the save file
bool GameController::replaySavedGame() {
    if (!replay.startFromFile(saveFileName())) return false;
    beginReplay();
    return true;
}

// shows the next move of the replay
void GameController::replayNext() {
    QVariantList before = cells();
    if (!isReplaying || !replay.next()) return;
    emit boardChanged();
    announceMove(before);
}

// back to the real game, which never changed
void GameController::stopReplay() {
    if (!isReplaying) return;
    isReplaying = false;
    emit boardChanged();
}

// called by qml once per second
void GameController::addSecond() {
    if (isReplaying || game.isGameOver()) return;
    if (game.currentPlayer() == Player::Red) redSeconds++;
    else blackSeconds++;
    emit timeChanged();
}

// the sound files are packed inside the program. windows plays them without stopping the game
void GameController::playSound(const QString& name) {
    QFile file(":/qt/qml/CheckersGame/sounds/" + name + ".wav");
    if (!file.open(QIODevice::ReadOnly)) return;

    // stop the previous sound before its data is replaced
    PlaySoundW(nullptr, nullptr, 0);
    soundData = file.readAll();
    PlaySoundW(reinterpret_cast<LPCWSTR>(soundData.constData()), nullptr,
               SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}

// the game on the screen: the replay while replaying, otherwise the real one
const Game& GameController::shown() const {
    if (isReplaying) return replay.getGame();
    return game;
}

// the legal moves from the selected square to this end square
joe::DoublyLinkedList<Move> GameController::movesTo(int end) const {
    joe::DoublyLinkedList<Move> result;
    joe::DoublyLinkedList<Move> moves = game.getLegalMoves();
    for (std::size_t i = 0; i < moves.getSize(); i++) {
        Move& m = moves.elemAt(i);
        if (toIndex(m.path.front()) == selectedIndex && toIndex(m.path.back()) == end)
            result.addtoTail(m);
    }
    return result;
}

// the squares that some of the moves to this end square pass through, but not all of them.
// empty when there is only one way to get there
QVariantList GameController::middleChoices(int end) const {
    QVariantList list;
    joe::DoublyLinkedList<Move> moves = movesTo(end);
    for (int square = 0; square < 64; square++) {
        std::size_t count = 0;
        for (std::size_t i = 0; i < moves.getSize(); i++)
            if (passesThrough(moves.elemAt(i), square)) count++;
        if (count > 0 && count < moves.getSize()) list.append(square);
    }
    return list;
}

// plays a move, then tells qml to draw the new board and animate the move
void GameController::playMove(const Move& m) {
    QVariantList before = cells();
    if (!game.makeMove(m)) return;
    clearSelection();
    emit boardChanged();
    announceMove(before);
}

// tells qml what the last move looked like. "before" is the board before the move
void GameController::announceMove(const QVariantList& before) {
    joe::DoublyLinkedList<Move> moves = shown().getMoveHistory();
    Move& m = moves.back();

    QVariantList path;
    for (std::size_t i = 0; i < m.path.getSize(); i++) {
        path.append(toIndex(m.path.elemAt(i)));
    }
    QVariantList captured;
    QVariantList capturedPieces;
    for (std::size_t i = 0; i < m.captured.getSize(); i++) {
        int square = toIndex(m.captured.elemAt(i));
        captured.append(square);
        capturedPieces.append(before[square]);
    }
    int piece = before[toIndex(m.path.front())].toInt();
    int after = cells()[toIndex(m.path.back())].toInt();
    emit movePlayed(path, piece, captured, capturedPieces, piece != after);
}

// forgets the selected piece, the hint and a half-made choice
void GameController::clearSelection() {
    selectedIndex = -1;
    pendingEnd = -1;
    hintStart = -1;
    hintEnd = -1;
    emit selectionChanged();
}

// both clocks back to zero
void GameController::resetTime() {
    redSeconds = 0;
    blackSeconds = 0;
    emit timeChanged();
}

// switches the screen to the replay
void GameController::beginReplay() {
    isReplaying = true;
    clearSelection();
    emit boardChanged();
}
