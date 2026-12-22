# ⚡ Circuit Cascade

A console puzzle game built in **C++** as a **Programming Fundamentals (PF) semester project** by **Muhammad Rizwan Qamar (F26-0561)**.

Circuit Cascade is played on an **8×8 board of wire tiles**. Energy starts at the **Source (S)** and flows along connected wires. Rotate and swap tiles to build a path from the source to a **Battery (B)**. When a battery receives energy, you complete a **circuit**: the powered wires are scored and replaced with new random tiles — and if those form another circuit, you get a **cascade** with a bigger multiplier. Reach the target score before your moves run out.

Two tiles are connected only if **both** have an arm (open side) on the side they share.

## 🎮 How to play

Enter your name (1–20 characters, letters/digits/spaces, at least one letter), then use the main menu: **1** Play a level, **2** How to play, **3** High scores, **0** Exit.

| Command | Example | Action |
|---|---|---|
| `R row col` | `R 4 2` | Rotate a tile a quarter turn clockwise. Uses one move. |
| `S row col dir` | `S 4 2 R` | Swap a tile with its neighbour (`U`/`D`/`L`/`R`). Uses one move. |
| `H` | `H` | Hint — suggests a good move. Limited per level, free. |
| `HELP` | `HELP` | Show commands and symbols. Free. |
| `Q` | `Q` | Quit the level (asks Y/N first; a quit level is not scored). |

Capital and small letters both work, as do long forms: `ROTATE`, `SWAP`, `HINT`, `QUIT`, `UP`, `DOWN`, `LEFT`, `RIGHT`.

**Refused moves use no move:** rotating the source, a battery or a cross; swapping with the source/battery or with an identical tile; cells outside the board; malformed commands.

### Tiles

| Tile | Code | Notes |
|---|---|---|
| Straight wire | `I` | Vertical at rotation 0 |
| Corner | `L` | Up + right at rotation 0 |
| T-junction | `T` | Up, right, down at rotation 0 |
| Cross | `X` | All four sides; never rotated |
| Source | `S` | Fixed; energy starts here |
| Battery | `B` | Fixed; power it to complete a circuit |

Powered wires are shown in yellow (`*` centre symbol); the source and batteries are coloured (green when powered).

### Circuits, cascades and scoring

After every accepted move, the program finds the powered network from the source. If at least one battery is powered:

- **Stage points = powered wire tiles × 10 × multiplier + 100 per powered battery**
- The multiplier is the stage number: ×1, ×2, then **×3 at most** (source/batteries are not counted as tiles)
- Every powered wire tile is replaced in place by a new random tile, then the board is checked again — a further circuit is a **cascade**, up to **10 stages** after one move

**Winning/losing:** reach the target score and the level is won, with a **bonus of 10 points per move left**, and the score enters the high-score table if it is good enough. If moves reach 0 first, the level is lost (no high score).

**Hints** try every legal move on a copy of the board: the first move that completes a circuit is suggested; otherwise the move that grows the powered network the most; otherwise "no single move helps".

## 🏆 Levels

| Level | Name | Fixed tiles | Moves | Target | Hints |
|---|---|---|---|---|---|
| 1 | First Spark | S at row 4 col 1; B at row 4 col 8 | 25 | 400 | 3 |
| 2 | Twin Cells | S at row 5 col 1; B at row 1 col 8 and row 8 col 8 | 22 | 1000 | 3 |
| 3 | Power Grid | S at row 4 col 4; B at row 1 col 1, row 1 col 8 and row 8 col 4 | 20 | 1800 | 2 |

Every other cell gets a weighted random tile (straight 30%, corner 35%, T-junction 25%, cross 10%) with a random rotation, and the start board is rebuilt until it contains no circuit.

## ✨ Features

- 8×8 board, 6 tile types, powered-network search (queue-based) from the source
- Rotate/swap moves with full input validation — invalid input never crashes the program or wastes a move
- Cascades with stage multiplier (up to ×3, max 10 stages), victory bonus for unused moves
- Hint system that searches legal moves on a board copy
- Top-5 high-score table (only won levels enter; equal scores keep their order)
- Coloured console board showing powered wires and where energy stops

## 📁 Project phases

The project was built in three phases (Phase 1 on paper; Phases 2 and 3 are two separate programs in this repository):

- **Phase 1 — Understand, Play and Design** (handwritten, on paper): play journal, pseudocode and flowcharts (designs D0–D7), and dry-run problems. No C++ code.
- **`phase-2/` — Phase 2: Build it all inside `main`.** The whole game in one `main` function: no user-defined functions, no global variables, no file handling. High scores live **in memory only** and are forgotten when the program ends. Includes the given `starter_data.txt` (constants/tables) and the high-score test files.
- **`phase-3/` — Phase 3: Functions and Files.** A copy of the Phase 2 program refactored so every job has its own function (prototypes, header comments, `main` under 40 lines, no duplicated logic), with high scores kept in **`highscores.txt`** via `fstream` — loaded at startup, saved after every change, all-or-nothing validation so a damaged file starts with an empty table and a warning, never half a table. The game otherwise behaves exactly as in Phase 2.

A text summary of the project manual is in [`docs/MANUAL-SUMMARY.md`](docs/MANUAL-SUMMARY.md).

## 🛠️ Concepts used

2D arrays, character arrays and C-strings, loops and conditionals, queue-based network search, weighted random generation, functions and prototypes, pass-by-value/reference, `const` array parameters, file handling (`fstream`), and thorough input validation. No `string`, `vector`, pointers or classes, per the project rules.

## ▶️ How to run

### Visual Studio
1. Create a new **Console App** project.
2. Add `phase-3/PH3_F26-0561_Muhammad_Rizwan_Qamar.cpp` (or the Phase 2 file) to the project.
3. Build (`Ctrl + Shift + B`) and run (`Ctrl + F5`).

### g++ (command line)
```bash
g++ -std=c++17 -o circuit-cascade phase-3/PH3_F26-0561_Muhammad_Rizwan_Qamar.cpp
./circuit-cascade
```

Phase 3 creates/reads `highscores.txt` in the working directory; delete it to start with an empty table. Use Windows Terminal or a recent Command Prompt for colours.

## 👤 Author

**Muhammad Rizwan Qamar** — F26-0561
GitHub: [@razi-37](https://github.com/razi-37)
