// a smaller menu button for the two button rows of the game window. it fades when disabled.
import QtQuick

MenuButton {
    width: 130
    height: 44
    textSize: 17
    opacity: enabled ? 1.0 : 0.5
}
