// the program starts here: the first window (splash screen, then the home menu)
// and the game window, which stays hidden until a game is opened.
import QtQuick
import QtQuick.Controls.Basic
import CheckersGame

ApplicationWindow {
    id: window
    width: 1200
    height: 700
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("Checkers")

    // the bridge to the c++ game. all the rules live there, qml only draws and forwards clicks
    GameController { id: controller }

    HomeMenu {
        id: homeMenu
        anchors.fill: parent
        visible: false
        game: controller
        onGameOpened: (message) => {
            gameWindow.open(message)
            window.hide()
        }
    }

    // splash screen: the logo, which fades out after 2 seconds
    Item {
        id: splash
        anchors.fill: parent

        Image {
            source: "../images/Logo.png"
            width: 400
            height: 300
            anchors.centerIn: parent
            fillMode: Image.PreserveAspectFit
        }

        Behavior on opacity { NumberAnimation { duration: 600 } }
        onOpacityChanged: if (opacity === 0) visible = false
    }

    Timer {
        interval: 2000
        running: true
        onTriggered: {
            homeMenu.visible = true
            splash.opacity = 0
        }
    }

    // when the game window is closed, show the menu again
    GameWindow {
        id: gameWindow
        game: controller
        onClosing: window.show()
    }
}
