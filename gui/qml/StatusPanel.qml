// the panel on the left of the board: turn, pieces, time, captured pieces and messages.
import QtQuick
import CheckersGame

Rectangle {
    id: panel
    required property GameController game
    required property var theme

    // result of the last button, for example "game saved"
    property alias message: messageText.text

    radius: 12
    color: "#C02A140A"
    border.width: 2
    border.color: "#C98A3B"

    Column {
        x: 14
        y: 12
        width: parent.width - 28
        spacing: 10

        Text {
            text: "Turn: " + (panel.game.turn === 1 ? "Red" : "Black")
            color: "#F5D08A"
            font.pixelSize: 28
            font.bold: true
        }
        Text {
            text: "Red pieces: " + panel.game.redCount + "   Time " + panel.game.redTime
            color: "#E8C98F"
            font.pixelSize: 20
        }
        Text {
            text: "Black pieces: " + panel.game.blackCount + "   Time " + panel.game.blackTime
            color: "#E8C98F"
            font.pixelSize: 20
        }

        Text {
            text: "Captured pieces"
            color: "#F5D08A"
            font.pixelSize: 20
            font.bold: true
        }
        // black pieces taken by red
        Row {
            height: 20
            spacing: 2
            Repeater {
                model: panel.game.blackCaptured
                PieceItem {
                    value: 2
                    width: 20
                    redColor: panel.theme.red
                    blackColor: panel.theme.black
                }
            }
        }
        // red pieces taken by black
        Row {
            height: 20
            spacing: 2
            Repeater {
                model: panel.game.redCaptured
                PieceItem {
                    value: 1
                    width: 20
                    redColor: panel.theme.red
                    blackColor: panel.theme.black
                }
            }
        }

        Text {
            id: messageText
            width: parent.width
            wrapMode: Text.WordWrap
            color: "#F5D08A"
            font.pixelSize: 18
        }
        Text {
            visible: panel.game.replaying
            text: panel.game.replayLeft > 0 ? "Replay: " + panel.game.replayLeft + " moves left"
                                            : "Replay finished"
            color: "white"
            font.pixelSize: 18
        }
        Text {
            visible: panel.game.choosingPath
            text: "Two paths lead there:\nclick a ringed square"
            color: "white"
            font.pixelSize: 18
        }
    }
}
