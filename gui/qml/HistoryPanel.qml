// the panel on the right of the board: the list of moves played so far.
import QtQuick
import CheckersGame

Rectangle {
    id: panel
    required property GameController game

    radius: 12
    color: "#C02A140A"
    border.width: 2
    border.color: "#C98A3B"

    Text {
        x: 14
        y: 10
        text: "Moves (row,col)"
        color: "#F5D08A"
        font.pixelSize: 20
        font.bold: true
    }

    ListView {
        id: moveList
        anchors.fill: parent
        anchors.margins: 14
        anchors.topMargin: 44
        clip: true
        model: panel.game.moveHistory
        delegate: Text {
            width: moveList.width
            text: modelData
            color: "#E8C98F"
            font.pixelSize: 16
            wrapMode: Text.WordWrap
        }
        onCountChanged: positionViewAtEnd()    // keep the newest move visible
    }
}
