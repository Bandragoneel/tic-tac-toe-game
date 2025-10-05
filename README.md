# Tic-Tac-Toe Game

A modular implementation of the classic Tic-Tac-Toe game in C, featuring multiple game modes and dynamic board sizing.

## Overview

This project implements a command-line Tic-Tac-Toe game that supports variable board sizes and three different game modes. The implementation demonstrates key programming concepts including dynamic memory allocation, modular design, file I/O, and structured programming.

## Features

- **Variable Board Size**: Supports board sizes from 3×3 to 10×10
- **Three Game Modes**:
  - Two Players (User vs User)
  - User vs Computer (with random AI)
  - Three Players (configurable human/computer players)
- **Dynamic Memory Allocation**: Board size determined at runtime
- **File Logging**: Complete game history saved to log file
- **Input Validation**: Prevents invalid moves and out-of-bounds input
- **Win Detection**: Checks rows, columns, and both diagonals
- **Draw Detection**: Identifies when board is full with no winner

## Game Rules

Players take turns placing their symbols on an N×N grid. The winner is the first player to get N identical symbols in a row (horizontally, vertically, or diagonally). If the board fills up with no winner, the game ends in a draw.

## Files

- `tictactoe.h` - Header file containing function prototypes and constants
- `tictactoe.c` - Main implementation file with all game logic
- `game_log.txt` - Generated log file tracking all moves (created during gameplay)

## Compilation

To compile the program, use:

```bash
gcc -o tictactoe tictactoe.c
```

## Usage

Run the compiled program:

```bash
./tictactoe
```

Follow the on-screen prompts to:
1. Select board size (3-10)
2. Choose game mode (1-3)
3. Play the game by entering row and column positions

## Example Gameplay

```
Enter board size N (3 <= N <= 10): 3

Select Game Mode:
1. Two Players (User vs User)
2. User vs Computer
3. Three Players
Enter choice (1-3): 1

Player X, enter row and column (0 to 2): 1 1
```

## Programming Concepts Demonstrated

- Dynamic memory allocation (`malloc`, `free`)
- 2D arrays using pointers
- File I/O operations
- Modular programming with header files
- Function-based design
- Input validation
- Algorithm implementation (win detection)

## Assignment Details

- **Course**: SE1012 - Programming Methodology
- **Assignment**: Tic-Tac-Toe Implementation
- **Date**: October 2025

## Author

Developed as part of SE1012 Programming Methodology coursework.
