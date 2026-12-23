// the home menu: new game, load, replay and exit.
import QtQuick
import QtQuick.Layouts
import CheckersGame

Item {
    id: menu
    required property GameController game

    // a game is ready to be shown. the message is displayed next to the board
    signal gameOpened(string message)

    Image {
        anchors.fill: parent
        source: "../images/HomeImage.png"
        fillMode: Image.PreserveAspectCrop
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 10

        // title with a dark copy behind it as a shadow
        Item {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: title.width
            Layout.preferredHeight: title.height
            Layout.bottomMargin: 10

            Text {
                x: 3
                y: 3
                text: title.text
                font: title.font
                color: "#000000"
                opacity: 0.45
            }
            Text {
                id: title
                text: "WELCOME BACK"
                color: "#F5D08A"
                font.pixelSize: 48
                font.bold: true
                font.letterSpacing: 4
            }
        }

        Text {
            text: "Choose your move"
            color: "#E8C98F"
            font.pixelSize: 18
            font.italic: true
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 14
        }

        MenuButton {
            text: "NEW GAME"
            onClicked: {
                menu.game.newGame()
                errorText.text = ""
                menu.gameOpened("")
            }
        }
        MenuButton {
            text: "LOAD"
            onClicked: {
                if (menu.game.loadGame()) {
                    errorText.text = ""
                    menu.gameOpened("Game loaded")
                } else {
                    errorText.text = "No saved game, or the file is damaged"
                }
            }
        }
        MenuButton {
            text: "REPLAY"
            onClicked: {
                if (menu.game.replaySavedGame()) {
                    errorText.text = ""
                    menu.gameOpened("")
                } else {
                    errorText.text = "No saved game to replay, or the file is damaged"
                }
            }
        }
        MenuButton {
            text: "EXIT"
            onClicked: Qt.quit()
        }

        // shown when load or replay fails
        Text {
            id: errorText
            color: "#F5D08A"
            font.pixelSize: 18
            Layout.alignment: Qt.AlignHCenter
        }
    }
}
