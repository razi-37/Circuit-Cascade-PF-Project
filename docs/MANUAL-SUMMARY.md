# Circuit Cascade — Project Manual Summary

Summary of the official semester project manual (Programming Fundamentals, C++).
The complete project has **three phases and two submissions**: Phase 1 on paper,
then Phases 2 and 3 (two separate programs) handed in together.

## The game

- 8×8 board of wire tiles. Energy starts at the Source (S) and flows along wires.
- Rotate (`R row col`) and swap (`S row col dir`) tiles to connect the source to a
  Battery (B). Two tiles connect only if both have an arm on their shared side.
- Completing a circuit scores the powered wires, replaces them with new random
  tiles, and may trigger cascades. Reach the target before moves run out.
- Tiles: Straight `I`, Corner `L`, T-junction `T`, Cross `X` (never rotated),
  Source `S` and Battery `B` (both fixed).
- Free commands: `H` hint (limited per level), `HELP`, `Q` quit (Y/N confirmation).
  Long forms and lower case also work. Refused moves use no move.
- Scoring: stage points = powered wire tiles × 10 × multiplier + 100 per powered
  battery; multiplier ×1, ×2, then ×3 at most; at most 10 stages per move.
  Win bonus: 10 points per move left. Only won levels enter the top-5 high scores.
- Levels: 1 First Spark (25 moves, target 400, 3 hints), 2 Twin Cells (22, 1000, 3),
  3 Power Grid (20, 1800, 2). Start boards never contain a circuit; random tiles
  are weighted 30/35/25/10 (straight/corner/T/cross).

## Phase 1 — Understand, Play and Design (paper)

Handwritten on paper, no C++: play journal, pseudocode + flowcharts for designs
D0 (whole system) to D7 (hints and high scores), dry-run problems P1–P5, and a
reflection page.

## Phase 2 — Build it all inside main

- All logic inside `main`; constants/tables (given starter data) above it.
- No user-defined functions, no global variables, no file handling, no
  `string`/`vector`/pointers. Headers: `iostream`, `iomanip`, `cstring`,
  `cstdlib`, `ctime`.
- High scores in memory only. Features F1–F11: name rules, menus, help screens,
  level start, board display, commands with every check, powered network,
  circuits/cascades/scoring, win/lose, hints, high-score table.
- Verified with fixed test boards V1–V4 (`DEV_TEST`) and tests T1–T10.

## Phase 3 — Functions and Files

- A copy of Phase 2 refactored: every job in its own function with prototype and
  header comment, no duplicated logic, `main` under 40 lines, no globals
  (constants fine), read-only arrays passed as `const`. Gameplay unchanged.
- High scores in `highscores.txt` (`fstream`): count on the first line, then
  name line + "score level" line per entry. Loaded at start, saved after every
  change. Missing file = empty table silently; damaged file = warning + empty
  table, all-or-nothing (never half a table). Unsorted files are sorted on load.
- Verified by re-running V1–V4 / T1–T10 plus file tests F1–F9 (valid, unsorted,
  empty, and five damaged-file cases).

## Final submission

One ZIP with exactly three files: `PH2_RollNo_Name.cpp`,
`PH3_RollNo_Name.cpp`, and the report PDF (cover page + Part A Phase 2 +
Part B Phase 3). Both programs build separately in Visual Studio with
0 errors and 0 warnings.
