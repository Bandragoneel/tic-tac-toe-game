#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX 10
#define LOG_FILE "game_log.txt"

// Function prototypes
char** initializeBoard(int n);
void freeBoard(char** board, int n);
void displayBoard(char** board, int n);
int getUserInput(char** board, int n, int* row, int* col, char player);
int validateMove(char** board, int n, int row, int col);
int checkWin(char** board, int n, int row, int col, char player);
int checkDraw(char** board, int n, int moves);
void generateComputerMove(char** board, int n, int* row, int* col);
void logMove(char** board, int n, int turn, char player, int row, int col);
void playTwoPlayer(char** board, int n);
void playUserVsComputer(char** board, int n);
void playThreePlayers(char** board, int n);
void clearLogFile();

int main(void) 
{
    int n, mode;
    char** board;
    
    srand(time(NULL)); // Seed random number generator
    clearLogFile(); // Clear previous game log
    
    printf("====================================\n");
    printf("   Welcome to Tic-Tac-Toe Game!\n");
    printf("====================================\n\n");
    
    // Get board size
    printf("Enter board size N (3 <= N <= 10): ");
    scanf("%d", &n);
    
    if (n < 3 || n > 10) 
    {
        printf("Error: N must be between 3 and 10.\n");
        return 1;
    }
    
    // Allocate memory for board
    board = initializeBoard(n);
    if (board == NULL)
    {
        printf("Error: Failed to allocate memory for the board.\n");
        return 1;
    }
    
    // Get game mode
    printf("\nSelect Game Mode:\n");
    printf("1. Two Players (User vs User)\n");
    printf("2. User vs Computer\n");
    printf("3. Three Players\n");
    printf("Enter choice (1-3): ");
    scanf("%d", &mode);
    
    if (mode < 1 || mode > 3)
    {
        printf("Error: Invalid game mode selected.\n");
        freeBoard(board, n);
        return 1;
    }
    
    printf("\n====================================\n");
    printf("         Game Starting!\n");
    printf("====================================\n\n");
    
    // Start game based on mode
    if (mode == 1)
    {
        playTwoPlayer(board, n);
    }
    else if (mode == 2)
    {
        playUserVsComputer(board, n);
    }
    else if (mode == 3)
    {
        playThreePlayers(board, n);
    }
    
    freeBoard(board, n); // Free allocated memory
    
    printf("\nThank you for playing!\n");
    printf("Game log saved to '%s'\n", LOG_FILE);
    
    return 0;
}

// Allocate memory for N x N board and initialize to empty
char** initializeBoard(int n)
{
    char** board;
    int i, j;
    
    board = (char**)malloc(n * sizeof(char*)); // Allocate row pointers
    if (board == NULL)
    {
        return NULL;
    }
    
    for (i = 0; i < n; i++)
    {
        board[i] = (char*)malloc(n * sizeof(char)); // Allocate each row
        if (board[i] == NULL)
        {
            for (j = 0; j < i; j++) // Free on failure
            {
                free(board[j]);
            }
            free(board);
            return NULL;
        }
    }
    
    for (i = 0; i < n; i++) // Initialize all cells to empty
    {
        for (j = 0; j < n; j++)
        {
            board[i][j] = ' ';
        }
    }
    
    return board;
}

// Free dynamically allocated board memory
void freeBoard(char** board, int n)
{
    int i;
    
    if (board == NULL)
    {
        return;
    }
    
    for (i = 0; i < n; i++) // Free each row
    {
        free(board[i]);
    }
    
    free(board); // Free board pointer
}

// Display board with row/column indices
void displayBoard(char** board, int n)
{
    int r, c;
    
    printf("\n");
    
    printf("   "); // Print column numbers
    for (c = 0; c < n; c++)
    {
        printf("  %d ", c);
    }
    printf("\n");
    
    for (r = 0; r < n; r++)
    {
        printf("   "); // Print top border
        for (c = 0; c < n; c++)
        {
            printf("----");
        }
        printf("-\n");
        
        printf("%d  ", r); // Print row number and cells
        for (c = 0; c < n; c++)
        {
            printf("| %c ", board[r][c]);
        }
        printf("|\n");
    }
    
    printf("   "); // Print bottom border
    for (c = 0; c < n; c++)
    {
        printf("----");
    }
    printf("-\n\n");
}

// Get row and column input from user
int getUserInput(char** board, int n, int* row, int* col, char player)
{
    printf("Player %c, enter row and column (0 to %d): ", player, n - 1);
    
    if (scanf("%d %d", row, col) != 2) // Check if two integers read
    {
        while (getchar() != '\n'); // Clear input buffer
        printf("Invalid input! Please enter two numbers.\n");
        return 0;
    }
    
    return 1;
}

// Check if move is within bounds and cell is empty
int validateMove(char** board, int n, int row, int col)
{
    if (row < 0 || row >= n || col < 0 || col >= n) // Check bounds
    {
        printf("Invalid position! Position must be between 0 and %d.\n", n - 1);
        return 0;
    }
    
    if (board[row][col] != ' ') // Check if cell occupied
    {
        printf("Cell already taken! Please choose another position.\n");
        return 0;
    }
    
    return 1;
}

// Check if player won by examining row, column, and diagonals
int checkWin(char** board, int n, int row, int col, char player)
{
    int i;
    int won = 1;
    
    won = 1; // Check row
    for (i = 0; i < n; i++)
    {
        if (board[row][i] != player)
        {
            won = 0;
            break;
        }
    }
    if (won == 1)
    {
        return 1;
    }
    
    won = 1; // Check column
    for (i = 0; i < n; i++)
    {
        if (board[i][col] != player)
        {
            won = 0;
            break;
        }
    }
    if (won == 1)
    {
        return 1;
    }
    
    if (row == col) // Check main diagonal
    {
        won = 1;
        for (i = 0; i < n; i++)
        {
            if (board[i][i] != player)
            {
                won = 0;
                break;
            }
        }
        if (won == 1)
        {
            return 1;
        }
    }
    
    if (row + col == n - 1) // Check anti-diagonal
    {
        won = 1;
        for (i = 0; i < n; i++)
        {
            if (board[i][n - 1 - i] != player)
            {
                won = 0;
                break;
            }
        }
        if (won == 1)
        {
            return 1;
        }
    }
    
    return 0;
}

// Check if board is full (draw condition)
int checkDraw(char** board, int n, int moves)
{
    if (moves >= n * n) // All cells filled
    {
        return 1;
    }
    return 0;
}

// Generate random valid move for computer
void generateComputerMove(char** board, int n, int* row, int* col)
{
    do // Keep generating until empty cell found
    {
        *row = rand() % n;
        *col = rand() % n;
    }
    while (board[*row][*col] != ' ');
}

// Write current move and board state to log file
void logMove(char** board, int n, int turn, char player, int row, int col)
{
    FILE* file;
    int r, c;
    
    file = fopen(LOG_FILE, "a"); // Open in append mode
    if (file == NULL)
    {
        printf("Warning: Could not open log file.\n");
        return;
    }
    
    fprintf(file, "========== Turn %d ==========\n", turn);
    fprintf(file, "Player %c placed at position (%d, %d)\n\n", player, row, col);
    
    fprintf(file, "Current Board State:\n");
    fprintf(file, "   ");
    for (c = 0; c < n; c++)
    {
        fprintf(file, "  %d ", c);
    }
    fprintf(file, "\n");
    
    for (r = 0; r < n; r++)
    {
        fprintf(file, "   ");
        for (c = 0; c < n; c++)
        {
            fprintf(file, "----");
        }
        fprintf(file, "-\n");
        
        fprintf(file, "%d  ", r);
        for (c = 0; c < n; c++)
        {
            fprintf(file, "| %c ", board[r][c]);
        }
        fprintf(file, "|\n");
    }
    
    fprintf(file, "   ");
    for (c = 0; c < n; c++)
    {
        fprintf(file, "----");
    }
    fprintf(file, "-\n\n");
    
    fclose(file);
}

// Clear log file and write header
void clearLogFile()
{
    FILE* file;
    
    file = fopen(LOG_FILE, "w"); // Open in write mode (overwrites)
    if (file != NULL)
    {
        fprintf(file, "====================================\n");
        fprintf(file, "      Tic-Tac-Toe Game Log\n");
        fprintf(file, "====================================\n\n");
        fclose(file);
    }
}

// Game mode 1: Two human players
void playTwoPlayer(char** board, int n)
{
    char player = 'X';
    int row, col;
    int turn = 0;
    int gameOver = 0;
    
    printf("Game Mode: Two Players (User vs User)\n");
    printf("Player 1 is 'X', Player 2 is 'O'\n\n");
    
    while (gameOver == 0)
    {
        displayBoard(board, n);
        
        if (getUserInput(board, n, &row, &col, player) == 0) // Get input
        {
            continue;
        }
        
        if (validateMove(board, n, row, col) == 0) // Validate move
        {
            continue;
        }
        
        board[row][col] = player; // Place move
        turn = turn + 1;
        
        logMove(board, n, turn, player, row, col); // Log to file
        
        if (checkWin(board, n, row, col, player) == 1) // Check win
        {
            displayBoard(board, n);
            printf("====================================\n");
            printf("   Player %c wins! Congratulations!\n", player);
            printf("====================================\n");
            gameOver = 1;
        }
        else if (checkDraw(board, n, turn) == 1) // Check draw
        {
            displayBoard(board, n);
            printf("====================================\n");
            printf("     It's a Draw! Well played!\n");
            printf("====================================\n");
            gameOver = 1;
        }
        else
        {
            player = (player == 'X') ? 'O' : 'X'; // Switch player
        }
    }
}

// Game mode 2: User vs Computer
void playUserVsComputer(char** board, int n)
{
    char player = 'X';
    int row, col;
    int turn = 0;
    int gameOver = 0;
    
    printf("Game Mode: User vs Computer\n");
    printf("You are 'X', Computer is 'O'\n\n");
    
    while (gameOver == 0)
    {
        displayBoard(board, n);
        
        if (player == 'X') // Human turn
        {
            if (getUserInput(board, n, &row, &col, player) == 0)
            {
                continue;
            }
            
            if (validateMove(board, n, row, col) == 0)
            {
                continue;
            }
        }
        else // Computer turn
        {
            printf("Computer is thinking...\n");
            generateComputerMove(board, n, &row, &col);
            printf("Computer plays at position (%d, %d)\n\n", row, col);
        }
        
        board[row][col] = player; // Place move
        turn = turn + 1;
        
        logMove(board, n, turn, player, row, col); // Log to file
        
        if (checkWin(board, n, row, col, player) == 1) // Check win
        {
            displayBoard(board, n);
            printf("====================================\n");
            if (player == 'X')
            {
                printf("   You win! Congratulations!\n");
            }
            else
            {
                printf("   Computer wins! Better luck next time!\n");
            }
            printf("====================================\n");
            gameOver = 1;
        }
        else if (checkDraw(board, n, turn) == 1) // Check draw
        {
            displayBoard(board, n);
            printf("====================================\n");
            printf("     It's a Draw! Well played!\n");
            printf("====================================\n");
            gameOver = 1;
        }
        else
        {
            player = (player == 'X') ? 'O' : 'X'; // Switch player
        }
    }
}

// Game mode 3: Three players (X, O, Z)
void playThreePlayers(char** board, int n)
{
    char players[] = {'X', 'O', 'Z'};
    int isHuman[3];
    int currentPlayer = 0;
    int row, col;
    int turn = 0;
    int gameOver = 0;
    int i;
    
    printf("Game Mode: Three Players\n");
    printf("Players use symbols: X, O, Z\n\n");
    
    printf("Configure players (1 = Human, 0 = Computer):\n"); // Setup players
    for (i = 0; i < 3; i++)
    {
        printf("Is Player %c human? (1/0): ", players[i]);
        scanf("%d", &isHuman[i]);
    }
    
    if (isHuman[0] == 0 && isHuman[1] == 0 && isHuman[2] == 0) // Ensure at least one human
    {
        printf("At least one player must be human. Setting Player X as human.\n");
        isHuman[0] = 1;
    }
    
    printf("\n");
    
    while (gameOver == 0)
    {
        displayBoard(board, n);
        
        char player = players[currentPlayer];
        
        if (isHuman[currentPlayer] == 1) // Human turn
        {
            if (getUserInput(board, n, &row, &col, player) == 0)
            {
                continue;
            }
            
            if (validateMove(board, n, row, col) == 0)
            {
                continue;
            }
        }
        else // Computer turn
        {
            printf("Computer (Player %c) is thinking...\n", player);
            generateComputerMove(board, n, &row, &col);
            printf("Computer (Player %c) plays at position (%d, %d)\n\n", player, row, col);
        }
        
        board[row][col] = player; // Place move
        turn = turn + 1;
        
        logMove(board, n, turn, player, row, col); // Log to file
        
        if (checkWin(board, n, row, col, player) == 1) // Check win
        {
            displayBoard(board, n);
            printf("====================================\n");
            if (isHuman[currentPlayer] == 1)
            {
                printf("   Player %c wins! Congratulations!\n", player);
            }
            else
            {
                printf("   Computer (Player %c) wins!\n", player);
            }
            printf("====================================\n");
            gameOver = 1;
        }
        else if (checkDraw(board, n, turn) == 1) // Check draw
        {
            displayBoard(board, n);
            printf("====================================\n");
            printf("     It's a Draw! Well played!\n");
            printf("====================================\n");
            gameOver = 1;
        }
        else
        {
            currentPlayer = (currentPlayer + 1) % 3; // Next player (cycles 0->1->2->0)
        }
    }
}
