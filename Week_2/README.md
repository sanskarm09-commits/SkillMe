# PixelForge: A Terminal 2D Game (Week 2)

Week 2 of the SkillMe C++ & DSA internship builds on Week 1 by refactoring the game into classes and adding obstacles, collision detection, a lives system, and a patrolling obstacle.

## What's New in Week 2
- **`Player` class:** Tracks `(x, y)` coordinates, `moves`, and `lives`, with bounds-checked `move(dx, dy)`.
- **`Obstacle` class:** Models static walls (`#`) and a moving patrol obstacle (`X`) stored in a `std::vector<Obstacle>`.
- **Non-overlapping random spawning:** Places 6 static obstacles (`#`) and 1 moving obstacle (`X`) without overlapping `@`, either `G`, or each other.
- **BFS reachability & optimal path:** Confirms both goals remain reachable around `#` at spawn and prints `Minimum possible moves (around #)` using BFS.
- **Refactored `draw()`:** Renders the 10×10 board, lives, moves, closer-goal tracker, and legend together.

## Rules
- **Controls:** `w` (up), `a` (left), `s` (down), `d` (right), `q` (quit). Single-key, case-insensitive input; multi-key inputs do not consume a move.
- **Boundaries:** Moving off the grid is blocked without costing a move or life.
- **Obstacles & Lives (3/3):**
  - Moving into `#` or `X` blocks the move, keeps `Moves` unchanged, and deducts 1 life.
  - After each valid move, `X` takes one step along its patrol axis and bounces off grid edges, `#`, and `G`. If it tries to step onto `@`, you lose 1 life and `X` reverses so they never overlap.
  - Losing all 3 lives ends the game with a Game Over message.
- **Winning:** Reach Goal 1 (fixed at `(8, 8)`) or Goal 2 (random, at least 3 Manhattan steps from spawn). Matching the BFS minimum prints `Perfect path!`.

## Build & Run (C++17)

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```
## Internship

This project was built during the remote [DSA internship](https://www.skill-me-intern.in/internships/cpp-dsa?utm_source=github&utm_medium=readme&utm_campaign=project_readme) at [SkillMe](https://www.skill-me-intern.in/?utm_source=github&utm_medium=readme). Each weekly milestone was reviewed and approved by the SkillMe team.

[![SkillMe DSA internship](https://img.shields.io/static/v1?label=SkillMe&message=DSA%20internship&color=4f46e5)](https://www.skill-me-intern.in/portfolio.html?student_id=2947)

Verified Proof of Work: https://www.skill-me-intern.in/portfolio.html?student_id=2947
