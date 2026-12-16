# CS213 – Programming II – Assignment 3

A C++ board-games project built around the reusable `BoardGame_Framework.h`.

## Included games
1. Classic X-O (3x3)
2. Memory Tic-Tac-Toe
3. Numerical Tic-Tac-Toe
4. Misère Tic-Tac-Toe
5. Diamond Tic-Tac-Toe
6. SUS
7. Four in a Row
8. 4x4 Tic-Tac-Toe
9. Pyramid Tic-Tac-Toe
10. 5x5 Tic-Tac-Toe
11. Word Tic-Tac-Toe

Every game supports Human, Random Computer and Smart AI players.

## Video Presentation
https://drive.google.com/file/d/1oblyDIVcSAzLioDzxXlmQV83cZowyT5Y/view?usp=sharing

## Build and run

### GUI (Windows)
Double-click `run_gui.bat`, or run it from the Developer Command Prompt. It builds
`BoardGamesGUI.exe` with MSVC and opens it. No external libraries are needed.

### Console
Developer Command Prompt:

```bat
cl /EHsc /std:c++17 /utf-8 *.cpp /Fe:Game.exe
Game.exe
```

g++:

```bash
g++ -std=c++17 *.cpp -o board_games
./board_games
```

## Numerical Tic-Tac-Toe
Choose menu option 3. Enter row, column, and number separated by spaces.
Rows and columns use zero-based indexes (0–2). Player 1 uses odd numbers
and Player 2 uses even numbers; each number from 1 to 9 can be used once.
A row, column, or diagonal totaling 15 wins.

## Team
See `team.txt` for the section, team IDs, contribution summary, and repository link.
