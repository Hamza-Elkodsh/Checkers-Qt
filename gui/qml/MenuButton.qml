// the wooden button used in the home menu. the smaller game button is built on top of it.
import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

Button {
    id: button
    property int textSize: 22

    Layout.preferredWidth: 260
    Layout.preferredHeight: 50
    Layout.alignment: Qt.AlignHCenter
    hoverEnabled: true

    // small grow effect on hover, shrink on press
    scale: button.down ? 0.96 : (button.hovered ? 1.06 : 1.0)
    Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutQuad } }

    // button text
    contentItem: Text {
        text: button.text
        color: button.hovered ? "#2A140A" : "#F5D08A"
        font.pixelSize: button.textSize
        font.bold: true
        font.letterSpacing: 2
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        Behavior on color { ColorAnimation { duration: 150 } }
    }

    // button shape
    background: Rectangle {
        radius: 14
        border.width: 3
        border.color: button.hovered ? "#FFE9B0" : "#C98A3B"
        gradient: Gradient {
            GradientStop {
                position: 0.0
                color: button.down ? "#6E3A17" : (button.hovered ? "#F5D08A" : "#8B4D26")
            }
            GradientStop {
                position: 1.0
                color: button.down ? "#4A2410" : (button.hovered ? "#D9A441" : "#5C2E12")
            }
        }
    }
}
