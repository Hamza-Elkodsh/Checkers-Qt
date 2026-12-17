# ♟️ Checkers

A two-player desktop Checkers game built with C++ and Qt.
Built as a team project showcasing data structures, game logic, and GUI development.

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C) ![Framework](https://img.shields.io/badge/framework-Qt-41CD52) ![Status](https://img.shields.io/badge/status-in%20development-orange)

---

## 🔍 What is Checkers?

**Checkers** is a strategy board game for two players, who move pieces diagonally and capture by jumping over their opponent. You win when your opponent has no pieces or no legal moves.

This project has two kinds of pieces:

- `Man` — moves diagonally forward
- `King` — a man that reached the far row, and can also move backward

---

## ✨ Features

| Feature | Status |
|---|---|
| Simple moves, captures and multi-jumps | 🔨 In progress |
| Forced capture, promotion and undo | 🗓️ Planned |
| Qt graphical interface with move highlighting | 🗓️ Planned |
| Save and load | 🗓️ Planned |
| Computer opponent | 💡 Optional |

---

## 🧠 Data Structures

- `LinkedList<Move>` — holds the legal moves for each turn
- `Stack` — records moves so they can be undone

---

## 🚀 Getting Started

1. Clone the repository.
2. Open the project in Qt Creator.
3. Select a build kit, then build and run.

---

## 🌿 Workflow

New code goes on a feature branch and is merged into `main` once it compiles and passes its tests.

```bash
git checkout -b feature/gui
git push -u origin feature/gui
```
