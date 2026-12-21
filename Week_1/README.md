# Terminal Grid Game

A turn-based 2D terminal grid game written in C++.

## Controls
- `w` / `W` + Enter — Move up
- `a` / `A` + Enter — Move left
- `s` / `S` + Enter — Move down
- `d` / `D` + Enter — Move right
- `q` / `Q` + Enter — Quit game

## Features
- 10×10 grid with random player spawn (`@`), one static goal (`G` at `(8, 8)`), and a second randomly placed goal (`G`).
- Single-key input validation and edge-blocking without incrementing the move counter.
- Live move counter and Manhattan distance tracker showing which goal is closer each turn.
- Displays the minimum possible moves (and flags a perfect path) upon winning.

## Build & Run

**Windows (PowerShell):**
```powershell
g++ -std=c++17 -static main.cpp -o game.exe
.\game.exe
```

**Linux / macOS:**
```bash
g++ -std=c++17 main.cpp -o game
./game
```