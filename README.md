# Circuit Cascade

A console-based C++ puzzle game where players rotate and swap wire tiles on an 8 × 8 grid to connect a power source (`S`) to batteries (`B`) and trigger cascading chain reactions.

## Authors

- **Ayyan Amir** (`26F-0058`)
- **Eman Javed** (`26F-0005`)

## Project Phases / Files

| File | Phase | Description |
| --- | --- | --- |
| `PH2_26F-0058_AyyanAmir.cpp` | **Phase 2** (No Functions, No File Handling) | Complete Circuit Cascade game implemented entirely inside `main()` without custom functions or file I/O; top-5 high scores are tracked in memory for the current session only. |
| `PH3_26F-0058_AyyanAmir.cpp` | **Phase 3** (Functions & File Handling) | Modularized implementation organized into functions with persistent top-5 high scores saved to and validated from `highscores.txt`. |

## Levels

| Level | Name | Moves | Target Score | Hints | Layout |
| --- | --- | --- | --- | --- | --- |
| 1 | First Spark | 25 | 400 | 3 | 1 source, 1 battery |
| 2 | Twin Cells | 22 | 1000 | 3 | 1 source, 2 batteries |
| 3 | Power Grid | 20 | 1800 | 2 | 1 source, 3 batteries |

## How to Play

Energy leaves the power source (`S`) and flows along connected wire arms. Two adjacent tiles connect only when **both** have an arm on their shared side. Rotate or swap tiles to complete a path from `S` to any battery (`B`).

### Tile Types & Colors

- **Straight (`|` / `-`)**: Connects opposite sides.
- **Corner (`+`)**: Connects two perpendicular sides.
- **T-junction (`+`)**: Connects three sides.
- **Cross (`+`)**: Connects all four sides (cannot be rotated).
- **Source (`S`)**: Fixed power source where energy originates.
- **Battery (`B`)**: Fixed target cell to power for points.
- **Colors (ANSI):**
  - **Yellow** = powered connected wire
  - **Red** = powered dead-end arm
  - **White** = unpowered wire

### Circuits, Cascades & Scoring

- Completing a circuit removes every powered wire tile and replaces it with a new random tile.
- If the newly generated tiles automatically form another circuit, it triggers a **Cascade** (up to **10** cascade stages per move).
- **Stage score formula:** `powered_tiles × 10 × stage_multiplier + powered_batteries × 100`
  - Stage multiplier increases per cascade stage: `x1`, `x2`, up to a maximum of `x3`.
- **Victory bonus:** `10` points for each remaining move.

## Commands

All commands are case-insensitive and use 1-based board coordinates (`1` to `8`).

| Command | Alias | Description | Example |
| --- | --- | --- | --- |
| `R row col` | `ROTATE row col` | Rotate tile 90° clockwise (costs 1 move) | `R 4 2` |
| `S row col U/D/L/R` | `SWAP row col UP/DOWN/LEFT/RIGHT` | Swap tile with an adjacent neighbor (costs 1 move) | `S 4 2 R` |
| `H` | `HINT` | Suggest a move that completes a circuit or expands the powered network (free, limited per level) | `H` |
| `HELP` | — | Show the command list (free) | `HELP` |
| `Q` | `QUIT` | Quit the current level (asks for confirmation) | `Q` |

## High Scores

- **Phase 2 (`PH2_26F-0058_AyyanAmir.cpp`):** Tracks the top **5** high scores in memory during the current session only (no file I/O).
- **Phase 3 (`PH3_26F-0058_AyyanAmir.cpp`):** Persists the top **5** high scores in `highscores.txt` (player name, score, and level) with validation when loading the file.

## Build & Run

Compile either phase with a C++ compiler such as `g++`:

```bash
# Phase 3 (Functions & File Handling)
g++ -std=c++17 PH3_26F-0058_AyyanAmir.cpp -o CircuitCascade_PH3

# Phase 2 (No Functions, No File Handling)
g++ -std=c++17 PH2_26F-0058_AyyanAmir.cpp -o CircuitCascade_PH2
```

Run the compiled executable:

- **Windows:** `CircuitCascade_PH3.exe` or `CircuitCascade_PH2.exe`
- **Linux/macOS:** `./CircuitCascade_PH3` or `./CircuitCascade_PH2`

> **Note:** The game uses ANSI escape codes for terminal colors and calls `system("pause")` when exiting from the main menu on Windows.
