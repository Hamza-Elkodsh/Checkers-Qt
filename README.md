<div align="center">

# Checkers

**A two-player desktop Checkers game built with C++ and Qt**

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C)
![Framework](https://img.shields.io/badge/framework-Qt-41CD52)
![Status](https://img.shields.io/badge/status-in%20development-orange)

</div>

---

## Overview

This project implements the game of Checkers in C++, with a graphical interface developed in Qt. The design separates the game logic from the user interface, so that the rules can be tested independently through a console version.

## Features

| Feature | Description | Status |
|---|---|---|
| Move generation | Simple moves, captures, multi-jumps and forced capture | In progress |
| Game management | Promotion, turn tracking, undo and win detection | Planned |
| Graphical interface | Interactive board with legal-move highlighting | Planned |
| Save and load | Store a game in a file and resume it later | Planned |
| Computer opponent | Single-player mode | Optional |

## Game Rules

1. Men move one square diagonally forward onto an empty square.
2. Pieces are captured by jumping over them onto an empty square.
3. Capturing is mandatory when available.
4. A piece must continue jumping while further captures are possible.
5. A man reaching the far row is promoted to king.
6. A player with no pieces or no legal moves loses.

## Getting Started

### Prerequisites

- A C++ compiler
- Qt and Qt Creator

### Build and Run

1. Clone the repository.
2. Open the project in Qt Creator.
3. Select a build kit.
4. Build and run the project.

## Development Workflow

All work is done on feature branches. The `main` branch receives only code that compiles and passes its tests.

```bash
git checkout main
git pull
git checkout -b feature/<name>
git push -u origin feature/<name>
```

## Responsibilities

| Component | Branch |
|---|---|
| Qt graphical interface | `feature/gui` |
| Save and load | `feature/save-load` |
