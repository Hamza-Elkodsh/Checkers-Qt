// the board: squares, pieces, animations, clicks and drag-and-drop.
// squares are numbered 0 to 63 (row * 8 + column), the same way as in the c++ code.
import QtQuick
import CheckersGame

Item {
    id: board
    required property GameController game
    required property var theme
    required property bool soundOn

    // size of one square
    property real cell: width / 8

    // the piece on this square is not drawn while it is still sliding
    property int hiddenSquare: -1

    // the timers wait until the slide is finished
    property bool pieceMoving: slider.visible

    function cancelAnimations() {
        slider.cancel()
    }

    // ---------- the 64 squares ----------
    Repeater {
        model: 64
        delegate: Item {
            x: (index % 8) * board.cell
            y: Math.floor(index / 8) * board.cell
            width: board.cell
            height: board.cell

            // the square itself, in the colours of the theme
            Rectangle {
                anchors.fill: parent
                color: (index % 8 + Math.floor(index / 8)) % 2 === 1
                       ? board.theme.dark : board.theme.light
            }

            // hint: green frame on the start and the end of the suggested move
            Rectangle {
                visible: index === board.game.hintFrom || index === board.game.hintTo
                anchors.fill: parent
                color: "#6040FF40"
                border.width: 3
                border.color: "#40FF40"
            }

            // the piece on this square (value 0 = empty). hidden while it slides or is dragged
            PieceItem {
                value: board.game.cells[index]
                visible: value !== 0 && index !== board.hiddenSquare
                         && !(mouseArea.dragging && index === mouseArea.pressSquare)
                highlighted: board.game.selected === index
                anchors.centerIn: parent
                width: parent.width * 0.78
                redColor: board.theme.red
                blackColor: board.theme.black
            }

            // white ring on the squares the selected piece can move to
            Rectangle {
                visible: board.game.targets.indexOf(index) >= 0
                anchors.centerIn: parent
                width: parent.width * 0.62
                height: width
                radius: width / 2
                color: "transparent"
                border.width: 3
                border.color: "white"
            }
        }
    }

    // ---------- what happens after a move ----------
    Connections {
        target: board.game

        function onBoardChanged() {
            slider.cancel()
            fadingPieces.model = []
        }

        function onMovePlayed(path, piece, captured, capturedPieces, crowned) {
            // a dropped piece is already there, so it does not slide
            if (!mouseArea.dropping) slider.start(path, piece)

            var taken = []
            for (var i = 0; i < captured.length; i++)
                taken.push({ square: captured[i], piece: capturedPieces[i] })
            fadingPieces.model = taken

            if (!board.soundOn) return
            if (board.game.gameOver) board.game.playSound("gameover")
            else if (crowned) board.game.playSound("king")
            else if (captured.length > 0) board.game.playSound("capture")
            else board.game.playSound("move")
        }
    }

    // captured pieces: already gone from the game, drawn here only to fade out
    Repeater {
        id: fadingPieces
        model: []
        delegate: PieceItem {
            value: modelData.piece
            width: board.cell * 0.78
            x: slider.squareX(modelData.square)
            y: slider.squareY(modelData.square)
            z: 1
            redColor: board.theme.red
            blackColor: board.theme.black

            // one after the other in a multi-jump
            SequentialAnimation on opacity {
                PauseAnimation { duration: 100 + index * 220 }
                NumberAnimation { to: 0; duration: 400 }
            }
        }
    }

    // the moving piece: slides from square to square along the path of the move
    PieceItem {
        id: slider
        property var path: []
        property int step: 0

        visible: false
        z: 2
        width: board.cell * 0.78
        redColor: board.theme.red
        blackColor: board.theme.black

        // position that centers a piece on a square
        function squareX(square) {
            return (square % 8) * board.cell + (board.cell - width) / 2
        }
        function squareY(square) {
            return Math.floor(square / 8) * board.cell + (board.cell - height) / 2
        }

        // puts the piece on the first square of the path and begins to slide
        function start(newPath, piece) {
            path = newPath
            step = 0
            value = piece
            x = squareX(path[0])
            y = squareY(path[0])
            board.hiddenSquare = path[path.length - 1]
            visible = true
            nextStep()
        }

        // slides to the next square of the path, or stops at the end
        function nextStep() {
            step++
            if (step >= path.length) {
                cancel()
                return
            }
            slideX.to = squareX(path[step])
            slideY.to = squareY(path[step])
            slide.start()
        }

        // hides the moving piece, so the normal piece is drawn again
        function cancel() {
            slide.stop()
            visible = false
            board.hiddenSquare = -1
        }

        ParallelAnimation {
            id: slide
            onFinished: slider.nextStep()

            NumberAnimation {
                id: slideX
                target: slider
                property: "x"
                duration: 220
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                id: slideY
                target: slider
                property: "y"
                duration: 220
                easing.type: Easing.InOutQuad
            }
        }
    }

    // ---------- clicks and drag-and-drop ----------
    // both end in the same c++ function, so the rules are never checked here
    MouseArea {
        id: mouseArea
        property int pressSquare: -1
        property real pressX: 0
        property real pressY: 0
        property bool dragging: false
        property bool dropping: false

        anchors.fill: parent

        // the square under a point, or -1 outside the board
        function squareAt(x, y) {
            if (x < 0 || y < 0 || x >= width || y >= height) return -1
            return Math.floor(y / board.cell) * 8 + Math.floor(x / board.cell)
        }

        onPressed: (mouse) => {
            pressSquare = squareAt(mouse.x, mouse.y)
            pressX = mouse.x
            pressY = mouse.y
        }

        // the drag begins after a small distance, so a shaky click is still a click
        onPositionChanged: (mouse) => {
            if (dragging || pressSquare < 0 || board.game.cells[pressSquare] === 0) return
            if (Math.abs(mouse.x - pressX) + Math.abs(mouse.y - pressY) < board.cell * 0.2) return
            if (board.game.selected !== pressSquare) board.game.clickSquare(pressSquare)
            dragging = board.game.selected === pressSquare    // false if this piece cannot move
        }

        // an illegal drop does nothing: the piece is drawn on its old square again
        onReleased: (mouse) => {
            var square = squareAt(mouse.x, mouse.y)
            if (dragging) {
                dragging = false
                dropping = true
                if (square !== pressSquare && board.game.targets.indexOf(square) >= 0)
                    board.game.clickSquare(square)
                dropping = false
            } else if (square === pressSquare) {
                board.game.clickSquare(square)
            }
        }

        onCanceled: dragging = false
    }

    // the piece under the mouse while dragging
    PieceItem {
        visible: mouseArea.dragging
        value: mouseArea.pressSquare >= 0 ? board.game.cells[mouseArea.pressSquare] : 0
        highlighted: true
        z: 3
        width: board.cell * 0.85
        x: mouseArea.mouseX - width / 2
        y: mouseArea.mouseY - height / 2
        redColor: board.theme.red
        blackColor: board.theme.black
    }
}
