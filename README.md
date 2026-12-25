# sudoku-project
Console based Sudoku game and backtracking solver written in C (C99) for BME

# Console-Based Sudoku Game & Solver (C)

A console-based Sudoku game and automatic solver written in **C (C99)** for the *Basics of Programming I* course at Budapest University of Technology and Economics (BME).

## Features
- Loads 9×9 Sudoku puzzles from plain text files (e.g., `puzzle1.txt`) with strict format and rule validation.
- Validates every user move against Sudoku row, column, and 3×3 box rules.
- Protects original puzzle clues (`given` cells) from being overwritten.
- Includes a recursive **backtracking solver** (`s` command) to automatically solve the puzzle from its original state.
- Dynamic 2D array memory management (`malloc` / `free`) with zero global variables and full input safety.

## Files
- `sudokuhmw.c` – Full C99 source code
- `puzzle1.txt` – Sample 9×9 Sudoku puzzle
- `Sudoku User Manuel.pdf` – User manual
- `SudokuDeveloperDocumentation .pdf` – Developer documentation (algorithms, functions, tests)

## How to Compile & Run
```bash
gcc -std=c99 -Wall -Wextra -pedantic sudokuhmw.c -o sudokuhmw
./sudokuhmw
