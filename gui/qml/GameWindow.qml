// the game window: two rows of buttons, the board in the middle and a panel on each side.
import QtQuick
import CheckersGame

Window {
    id: gameWindow
    required property GameController game

    // colour themes: board squares and pieces
    property var themes: [
        { name: "WOOD",   light: "#F5D08A", dark: "#8B4D26", red: "#E02020", black: "#333333" },
        { name: "OCEAN",  light: "#CFE8F3", dark: "#2F6690", red: "#FF7043", black: "#102A43" },
        { name: "FOREST", light: "#E9EDC9", dark: "#4F772D", red: "#C1121F", black: "#2B2D20" }
    ]
    property int themeIndex: 0
    property var theme: themes[themeIndex]
    property bool soundOn: true
    property bool autoPlay: false    // replay: show the next move without pressing the next button

    width: 1200
    height: 700
    minimumWidth: 1100
    minimumHeight: 640
    title: qsTr("Checkers")
    visible: false
    color: "#2A140A"

    // shows the window with a message in the status panel
    function open(message) {
        statusPanel.message = message
        show()
    }

    // stop everything that is still moving before the window goes away
    onClosing: {
        board.cancelAnimations()
        game.stopReplay()
    }

    // ---------- background ----------
    Image {
        anchors.fill: parent
        source: "../images/GameBoard.jpeg"
        fillMode: Image.PreserveAspectCrop
    }

    // ---------- top buttons ----------
    Row {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 16
        spacing: 10

        GameButton {
            text: "BACK"
            onClicked: gameWindow.close()
        }
        GameButton {
            text: "NEW GAME"
            onClicked: {
                gameWindow.game.newGame()
                statusPanel.message = ""
            }
        }
        GameButton {
            text: "UNDO"
            enabled: !gameWindow.game.replaying
            onClicked: {
                gameWindow.game.undo()
                statusPanel.message = ""
            }
        }
        GameButton {
            text: "REDO"
            enabled: !gameWindow.game.replaying
            onClicked: {
                gameWindow.game.redo()
                statusPanel.message = ""
            }
        }
        GameButton {
            text: "HINT"
            enabled: !gameWindow.game.replaying
            onClicked: gameWindow.game.showHint()
        }
        GameButton {
            text: "SAVE"
            onClicked: statusPanel.message = gameWindow.game.saveGame()
                       ? "Game saved" : "Save failed"
        }
        GameButton {
            text: "LOAD"
            onClicked: statusPanel.message = gameWindow.game.loadGame()
                       ? "Game loaded" : "No saved game, or the file is damaged"
        }
    }

    // ---------- bottom buttons ----------
    Row {
        anchors.horizontalCenter: parent.horizontalCenter
        y: parent.height - 60
        spacing: 10

        // each click goes to the next mode: two players, easy computer, hard computer
        GameButton {
            width: 170
            text: ["2 PLAYERS", "VS EASY", "VS HARD"][gameWindow.game.aiLevel]
            onClicked: gameWindow.game.setAiLevel((gameWindow.game.aiLevel + 1) % 3)
        }
        GameButton {
            text: gameWindow.game.replaying ? "STOP" : "REPLAY"
            onClicked: {
                if (gameWindow.game.replaying) gameWindow.game.stopReplay()
                else if (gameWindow.game.replayGame()) statusPanel.message = ""
                else statusPanel.message = "Play some moves first"
            }
        }
        GameButton {
            text: "NEXT"
            enabled: gameWindow.game.replaying && gameWindow.game.replayLeft > 0
            onClicked: gameWindow.game.replayNext()
        }
        GameButton {
            text: gameWindow.autoPlay ? "AUTO: ON" : "AUTO: OFF"
            onClicked: gameWindow.autoPlay = !gameWindow.autoPlay
        }
        GameButton {
            width: 180
            text: "THEME: " + gameWindow.theme.name
            onClicked: gameWindow.themeIndex = (gameWindow.themeIndex + 1) % gameWindow.themes.length
        }
        GameButton {
            text: gameWindow.soundOn ? "SOUND: ON" : "SOUND: OFF"
            onClicked: gameWindow.soundOn = !gameWindow.soundOn
        }
    }

    // ---------- board and side panels ----------
    StatusPanel {
        id: statusPanel
        x: 20
        y: board.y
        width: Math.min(300, (parent.width - board.width) / 2 - 60)
        height: board.height
        game: gameWindow.game
        theme: gameWindow.theme
    }

    HistoryPanel {
        x: parent.width - width - 20
        y: board.y
        width: statusPanel.width
        height: board.height
        game: gameWindow.game
    }

    // fitted to the 8x8 grid of the background image, centered in the window
    GameBoard {
        id: board
        width: parent.height * 0.64
        height: width
        x: (parent.width - width) / 2
        y: (parent.height - height) / 2
        game: gameWindow.game
        theme: gameWindow.theme
        soundOn: gameWindow.soundOn
    }

    // ---------- game over banner, in the middle of the board ----------
    Rectangle {
        visible: gameWindow.game.gameOver
        anchors.centerIn: board
        width: bannerText.width + 60
        height: 56
        radius: 12
        color: "#E02A140A"
        border.width: 3
        border.color: "#F5D08A"

        Text {
            id: bannerText
            anchors.centerIn: parent
            text: gameWindow.game.winner === 0 ? "DRAW - 40 moves without a capture"
                  : "GAME OVER - " + (gameWindow.game.winner === 1 ? "Red" : "Black") + " wins!"
            color: "#F5D08A"
            font.pixelSize: 26
            font.bold: true
        }
    }

    // ---------- timers ----------
    // the computer answers a moment after the player's move
    Timer {
        interval: 700
        repeat: true
        running: gameWindow.game.computerTurn && gameWindow.visible && !board.pieceMoving
        onTriggered: gameWindow.game.playComputerMove()
    }

    // shows the next move of a replay when auto is on
    Timer {
        interval: 900
        repeat: true
        running: gameWindow.autoPlay && gameWindow.game.replaying && gameWindow.game.replayLeft > 0
                 && gameWindow.visible && !board.pieceMoving
        onTriggered: gameWindow.game.replayNext()
    }

    // counts the thinking time of the player whose turn it is
    Timer {
        interval: 1000
        repeat: true
        running: gameWindow.visible && !gameWindow.game.gameOver && !gameWindow.game.replaying
        onTriggered: gameWindow.game.addSecond()
    }
}
