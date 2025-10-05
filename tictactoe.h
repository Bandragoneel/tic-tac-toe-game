#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Constants
#define MAX 10
#define LOG_FILE "game_log.txt"

// Function prototypes for board management
char** initializeBoard(int n);
void freeBoard(char** board, int n);
void displayBoard(char** board, int n);

// Function prototypes for game input and validation
int getUserInput(char** board, int n, int* row, int* col, char player);
int validateMove(char** board, int n, int row, int col);

// Function prototypes for game logic
int checkWin(char** board, int n, int row, int col, char player);
int checkDraw(char** board, int n, int moves);
void generateComputerMove(char** board, int n, int* row, int* col);

// Function prototypes for file operations
void logMove(char** board, int n, int turn, char player, int row, int col);
void clearLogFile();

// Function prototypes for game modes
void playTwoPlayer(char** board, int n);
void playUserVsComputer(char** board, int n);
void playThreePlayers(char** board, int n);

#endif
