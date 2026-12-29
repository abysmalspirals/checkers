# Checkers

A checkers game written in C with the SDL3 library. Play against a friend on
the same computer or against the machine.

The game's interface is in French.

## Features

- Two game modes: **Humain** (2 players) and **Machine** (against the computer)
- Choice of colour for player 1: white (**Blanc**) or brown (**Marron**)
- Mandatory captures, multiple captures and promotion to king
- Display of the possible moves for the selected piece
- Undo the last move (**Retour**) and start a new game (**Recommencer**)
- Move history at the end of the game
- Wins and losses saved in `scores.txt`

The computer picks its moves at random from the legal ones.

## Rules

- The board has 8 x 8 squares and each player starts with 12 pieces.
- White always plays first.
- A regular piece moves one square forward diagonally.
- Captures are mandatory. If the same piece can capture again, it continues.
- A piece that reaches the last row becomes a king.
- A king moves one square diagonally, forward or backward.
- A player with no pieces left or no possible move loses.

## Controls

| Action | Control |
| --- | --- |
| Select or move a piece | Left click |
| Open or close the in-game menu | Esc or the yellow menu button |
| Quit from the main menu | Esc or **Quitter** |

## Installation (Windows)

You need [MSYS2](https://www.msys2.org/) and SDL **3.4 or later**.

1. In the **MSYS2 UCRT64** terminal, install the tools:

   ```
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-sdl3
   ```

2. Add `C:\msys64\ucrt64\bin` to the Windows `PATH`.

## Build and run

From the project folder:

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\checkers.exe
```

With VS Code, open the `checkers` folder (not `src`), choose
**Debug checkers (gdb)** in Run and Debug, then press **F5**.

## Project structure

| File | Purpose |
| --- | --- |
| `src/feuille1.c` | Start menu |
| `src/feuille2.c` | Main program and game screen |
| `src/feuille3.c` | End screen and move history |
| `src/board.c` | Game rules |
| `src/ai.c` | Computer player |
| `src/ui.c` | Colours, buttons and text |
| `src/scores.c` | Score saving |
| `src/historique.c` | List of moves |
| `src/menu_demo.c` | Standalone menu test |
| `assets/` | Piece images |
| `tools/make_images.py` | Image generator |

## Sources

- [SDL3 documentation](https://wiki.libsdl.org/SDL3/)
- [SDL3 "points" example](https://examples.libsdl.org/SDL3/renderer/04-points/),
  adapted for the moving points in the menu
- AI was used for part of the code, debugging and writing parts of this README.

## Authors

- MAGRI Ala
- MESKINI Rim
- NKOUMA Junior Alexandros
- TIYAR Ayman
- MARDAOUI Mohamed Amine
