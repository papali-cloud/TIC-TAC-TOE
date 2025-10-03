#include <stdio.h>
#include <stdlib.h>

// Global array to represent the board.
// Index 1 through 9 correspond to the positions on the board.
char board[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

/**
 * @brief Draws the current state of the Tic-Tac-Toe board.
 * * Displays the 3x3 grid with the current marks (X or O) or position numbers.
 */
void drawBoard() {
    // Clear screen for a cleaner display (works in most terminals)
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    printf("\n\n\tTic Tac Toe Game\n\n");

    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");

    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c \n", board[1], board[2], board[3]);

    printf("_____|_____|_____\n");
    printf("     |     |     \n");

    printf("  %c  |  %c  |  %c \n", board[4], board[5], board[6]);

    printf("_____|_____|_____\n");
    printf("     |     |     \n");

    printf("  %c  |  %c  |  %c \n", board[7], board[8], board[9]);

    printf("     |     |     \n\n");
}

/**
 * @brief Checks if a player has won or if the game is a draw.
 * * @return 1 if a player has won
 * @return 0 if the game is a draw
 * @return -1 if the game is still in progress
 */
int checkWin() {
    // --- Check Horizontal Wins (Rows) ---
    if (board[1] == board[2] && board[2] == board[3])
        return 1;
    else if (board[4] == board[5] && board[5] == board[6])
        return 1;
    else if (board[7] == board[8] && board[8] == board[9])
        return 1;

    // --- Check Vertical Wins (Columns) ---
    else if (board[1] == board[4] && board[4] == board[7])
        return 1;
    else if (board[2] == board[5] && board[5] == board[8])
        return 1;
    else if (board[3] == board[6] && board[6] == board[9])
        return 1;

    // --- Check Diagonal Wins ---
    else if (board[1] == board[5] && board[5] == board[9])
        return 1;
    else if (board[3] == board[5] && board[5] == board[7])
        return 1;

    // --- Check for Draw (If all spaces are filled) ---
    else if (board[1] != '1' && board[2] != '2' && board[3] != '3' &&
             board[4] != '4' && board[5] != '5' && board[6] != '6' &&
             board[7] != '7' && board[8] != '8' && board[9] != '9')
        return 0; // Draw
    
    // --- Game Still in Progress ---
    else
        return -1; // Game is ongoing
}

/**
 * @brief The main function containing the game loop and logic.
 */
int main() {
    int player = 1; // Start with Player 1
    int choice;     // User input for position (1-9)
    char mark;      // 'X' or 'O'
    int gameStatus; // -1 (Continue), 0 (Draw), 1 (Win)

    do {
        // Determine current player and their mark
        drawBoard();
        player = (player % 2) ? 1 : 2; // Player alternates between 1 and 2
        mark = (player == 1) ? 'X' : 'O';

        printf("Player %d (%c), enter a number (1-9): ", player, mark);
        
        // Input validation loop
        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 9 || board[choice] == 'X' || board[choice] == 'O') {
            printf("Invalid move or position taken. Try again: ");
            // Clear the input buffer to prevent infinite loops on non-integer input
            while(getchar() != '\n'); 
        }

        // Update the board
        if (choice >= 1 && choice <= 9 && board[choice] != 'X' && board[choice] != 'O') {
            board[choice] = mark;
        }

        // Check the game status
        gameStatus = checkWin();

        player++; // Increment player for the next turn

    } while (gameStatus == -1); // Continue loop while game is in progress

    // Game is over: Draw the final board and print the result
    drawBoard();

    if (gameStatus == 1) {
        // The player who just made the winning move was the previous player, 
        // so we subtract 1 from the incremented 'player' variable.
        printf("==> Player %d WINS! Congratulations! <==\n", --player);
    } else {
        printf("==> Game is a DRAW! <==\n");
    }

    return 0;
}
