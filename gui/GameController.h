// the bridge between the c++ game and the qml screens.
// qml reads the properties and calls the functions, all the rules stay in the game folder.
#pragma once
#include "../game/Game.h"
#include "../game/ComputerPlayer.h"
#include "../game/Replay.h"
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

class GameController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    // the board as 64 numbers: 0 empty, 1 red, 2 black, 3 red king, 4 black king
    Q_PROPERTY(QVariantList cells READ cells NOTIFY boardChanged)

    // the selected square (-1 if none) and the squares its piece can go to
    Q_PROPERTY(int selected READ selected NOTIFY selectionChanged)
    Q_PROPERTY(QVariantList targets READ targets NOTIFY selectionChanged)

    // true while the player must pick one of two capture paths
    Q_PROPERTY(bool choosingPath READ choosingPath NOTIFY selectionChanged)

    // start and end square of the suggested move, -1 if there is none
    Q_PROPERTY(int hintFrom READ hintFrom NOTIFY selectionChanged)
    Q_PROPERTY(int hintTo READ hintTo NOTIFY selectionChanged)

    // whose turn it is: 1 red, 2 black
    Q_PROPERTY(int turn READ turn NOTIFY boardChanged)
    Q_PROPERTY(int redCount READ redCount NOTIFY boardChanged)
    Q_PROPERTY(int blackCount READ blackCount NOTIFY boardChanged)

    // red pieces taken by black, and black pieces taken by red
    Q_PROPERTY(int redCaptured READ redCaptured NOTIFY boardChanged)
    Q_PROPERTY(int blackCaptured READ blackCaptured NOTIFY boardChanged)

    // one line of text per move
    Q_PROPERTY(QStringList moveHistory READ moveHistory NOTIFY boardChanged)

    // the winner has a meaning only when the game is over: 1 red, 2 black, 0 draw
    Q_PROPERTY(bool gameOver READ gameOver NOTIFY boardChanged)
    Q_PROPERTY(int winner READ winner NOTIFY boardChanged)

    // 0 two players, 1 easy computer, 2 hard computer. the computer is always black
    Q_PROPERTY(int aiLevel READ aiLevel NOTIFY boardChanged)
    Q_PROPERTY(bool computerTurn READ computerTurn NOTIFY boardChanged)

    // thinking time of each player, for example 2:05
    Q_PROPERTY(QString redTime READ redTime NOTIFY timeChanged)
    Q_PROPERTY(QString blackTime READ blackTime NOTIFY timeChanged)

    // replay: is one running, and how many moves are not shown yet
    Q_PROPERTY(bool replaying READ replaying NOTIFY boardChanged)
    Q_PROPERTY(int replayLeft READ replayLeft NOTIFY boardChanged)

public:
    explicit GameController(QObject* parent = nullptr);

    // ---------- values of the properties above ----------
    QVariantList cells() const;
    int selected() const;
    QVariantList targets() const;
    bool choosingPath() const;
    int hintFrom() const;
    int hintTo() const;
    int turn() const;
    int redCount() const;
    int blackCount() const;
    int redCaptured() const;
    int blackCaptured() const;
    QStringList moveHistory() const;
    bool gameOver() const;
    int winner() const;
    int aiLevel() const;
    bool computerTurn() const;
    QString redTime() const;
    QString blackTime() const;
    bool replaying() const;
    int replayLeft() const;

    // ---------- playing ----------
    Q_INVOKABLE void newGame();
    Q_INVOKABLE void clickSquare(int index);
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();
    Q_INVOKABLE void showHint();

    // ---------- computer opponent ----------
    Q_INVOKABLE void setAiLevel(int newLevel);
    Q_INVOKABLE void playComputerMove();

    // ---------- files ----------
    // both return false if it did not work
    Q_INVOKABLE bool saveGame();
    Q_INVOKABLE bool loadGame();

    // ---------- replay ----------
    // the first two return false if there is nothing to replay
    Q_INVOKABLE bool replayGame();
    Q_INVOKABLE bool replaySavedGame();
    Q_INVOKABLE void replayNext();
    Q_INVOKABLE void stopReplay();

    // ---------- time and sound ----------
    Q_INVOKABLE void addSecond();

    // the name is move, capture, king or gameover
    Q_INVOKABLE void playSound(const QString& name);

signals:
    void boardChanged();
    void selectionChanged();
    void timeChanged();

    // sent after the board has changed, so qml can animate the move:
    // the squares of the path, the piece before the move, the captured squares,
    // the pieces that stood on them, and whether the piece became a king
    void movePlayed(const QVariantList& path, int piece, const QVariantList& captured,
                    const QVariantList& capturedPieces, bool crowned);

private:
    // how many moves ahead the hard computer looks
    static const int AI_DEPTH = 4;

    // the real game, and the replay with its own board
    Game game;
    Replay replay;
    bool isReplaying = false;

    int level = 0;
    int redSeconds = 0;
    int blackSeconds = 0;

    // squares are numbered 0 to 63 (row * 8 + column), and -1 means none
    int selectedIndex = -1;
    int hintStart = -1;
    int hintEnd = -1;

    // a destination that was clicked while two capture paths lead to it
    int pendingEnd = -1;

    // the sound must stay in memory while windows plays it
    QByteArray soundData;

    const Game& shown() const;
    joe::DoublyLinkedList<Move> movesTo(int end) const;
    QVariantList middleChoices(int end) const;
    void playMove(const Move& m);
    void announceMove(const QVariantList& before);
    void clearSelection();
    void resetTime();
    void beginReplay();
};
