// draws one checkers piece.
import QtQuick

Rectangle {
    id: piece
    property int value: 0               // 1 red, 2 black, 3 red king, 4 black king
    property bool isRed: value === 1 || value === 3
    property bool highlighted: false    // white border, for the selected piece
    property color redColor: "#E02020"
    property color blackColor: "#333333"

    height: width
    radius: width / 2
    color: isRed ? redColor : blackColor
    border.width: highlighted ? 4 : 2
    border.color: highlighted ? "white" : Qt.darker(color, 1.7)

    // inner ring
    Rectangle {
        anchors.centerIn: parent
        width: parent.width * 0.62
        height: width
        radius: width / 2
        color: "transparent"
        border.width: 2
        border.color: Qt.darker(piece.color, 1.7)
    }

    // crown on kings
    Image {
        visible: piece.value >= 3
        anchors.centerIn: parent
        width: parent.width * 0.6
        height: width
        source: "../images/crown.png"
        smooth: true
        mipmap: true
    }
}
