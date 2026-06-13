# Minesweeper

A terminal-based Minesweeper game written in C for Windows.

## Requirements

- Windows OS
- GCC compiler (e.g. [MinGW](https://www.mingw-w64.org/) or MSYS2)

## How to Compile

```bash
gcc main.c -o minesweeper
```

## How to Run

```bash
./minesweeper
```

On first launch you will be prompted to create a profile before you can play.

## How to Play

### Navigation (all menus)

| Key | Action |
|-----|--------|
| `W` / `S` | Move selection up / down |
| `Space` | Confirm selection |

### In-Game Controls

| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move cursor |
| `I` | Inspect (reveal) tile |
| `F` | Flag / unflag tile |
| `Q` | Quit current game |

### Goal

Reveal all tiles that do **not** contain a mine. If you inspect a mine, you lose.
Numbers on revealed tiles show how many mines are in the 8 surrounding tiles.
Use flags to mark tiles you think are mines.

## Game Modes

### Classic

| Difficulty | Grid | Mines |
|------------|------|-------|
| Easy | 8 × 8 | 10 |
| Hard | 10 × 15 | 35 |

### Custom

Load a level from the `levels/` folder. Select **Custom Game** from the game type menu and enter the filename (without the `.txt` extension).

## Level Editor

Select **Create Level** from the main menu.

1. Enter a filename for the new level.
2. Choose grid size (rows: 5–10, columns: 5–15).
3. Place or remove mines, then finish to save.

| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move cursor |
| `P` | Place mine |
| `R` | Remove mine |
| `F` | Finish and save |
| `Q` | Quit without saving |

Level files are saved as `.txt` files inside the `levels/` folder.

## Profiles

- Up to 10 profiles supported.
- Names must be **3–20 uppercase letters only** (no numbers or symbols).
- Win/loss stats and your 3 most recent games are saved per profile.
- Data is stored in `game.bin` (profiles) and `rankings.bin` (leaderboard).

## Leaderboard

Top 10 fastest winning times are tracked separately for Easy and Hard classic modes.
