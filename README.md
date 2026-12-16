# CS213 – Programming II – Assignment 3

A C++ board-games project built around the reusable `BoardGame_Framework.h`.

## Included games
1. Classic X-O (3x3)
2. Memory Tic-Tac-Toe
3. Numerical Tic-Tac-Toe
4. Misère Tic-Tac-Toe
5. Diamond Tic-Tac-Toe

## Video Presentation
https://drive.google.com/file/d/1oblyDIVcSAzLioDzxXlmQV83cZowyT5Y/view?usp=sharing

## Build and run
Compile the source files together with a C++17-compatible compiler:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp XO_Game.cpp MemoryXO_Game.cpp Numerical_Board.cpp MisereTicTacToe.cpp DiamondTicTacToe.cpp -o board_games
./board_games
```

On Windows, run the generated `board_games.exe`.

## Numerical Tic-Tac-Toe
Choose menu option 3. Enter row, column, and number separated by spaces.
Rows and columns use zero-based indexes (0–2). Player 1 uses odd numbers
and Player 2 uses even numbers; each number from 1 to 9 can be used once.
A row, column, or diagonal totaling 15 wins.

## Team
See `team.txt` for the section, team IDs, contribution summary, and repository link.
