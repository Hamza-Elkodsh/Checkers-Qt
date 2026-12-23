# builds the gui: the c++ game engine, the bridge to qml, and the qml files.
cmake_minimum_required(VERSION 3.16)

project(CheckersGame VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

# the program: main plus the game engine (the rules), which does not know about qt
qt_add_executable(appCheckersGame
    main.cpp
    ../game/Board.cpp
    ../game/MoveGenerator.cpp
    ../game/Game.cpp
    ../game/ComputerPlayer.cpp
    ../game/Replay.cpp
)

# the qml files, the bridge class, and the pictures and sounds packed inside the program
qt_add_qml_module(appCheckersGame
    URI CheckersGame
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/HomeMenu.qml
        qml/MenuButton.qml
        qml/GameWindow.qml
        qml/GameButton.qml
        qml/GameBoard.qml
        qml/PieceItem.qml
        qml/StatusPanel.qml
        qml/HistoryPanel.qml
    SOURCES
        GameController.h
        GameController.cpp
    RESOURCES
        images/Logo.png
        images/HomeImage.png
        images/GameBoard.jpeg
        images/crown.png
        sounds/move.wav
        sounds/capture.wav
        sounds/king.wav
        sounds/gameover.wav
)

set_target_properties(appCheckersGame PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# winmm is the windows sound library
target_link_libraries(appCheckersGame
    PRIVATE Qt6::Quick winmm
)

install(TARGETS appCheckersGame
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
