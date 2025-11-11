// Minesweeper game in C
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Self defined header files
#include "design.h"
#include "menu.h"
#include "minesweeper.h"
#include "scores.h"

// Defining universal constants
#define SIZE 9
#define M 10
#define MINES_COUNT 10

// Defining universal variable
time_t begin, stop;
double time_taken;
int done = 0;
int flag_count = 0;

// Function prototype of used functions
void display_board(void);
void moves(char move[M]);
void start(char board[SIZE][SIZE], char display[SIZE][SIZE]);

// Main menu for minesweeper
void play_minesweeper(void)
{
    // Welcome to the Game
    printf("\n");
    print_design(100);
    printf("\n");
    char title[] = "WELCOME TO MINESWEEPER";
    int len = strlen(title);
    print_design(len);
    printf("%s\n", title);
    print_design(len);
    printf("\n");

    // Display rules of game
    char rule[] = "RULES:";
    int rule_len = strlen(rule);
    printf("%s\n", rule);
    print_design(rule_len);
    printf("1. Only integer value of coordinates are valid.\n");
    printf("2. Enter your moves in following format: \n");
    printf("\t ROW,<NO SPACE>COLUMN   example: 2,3\n");
    printf("3. Enable flag (max 10 flags allowed) in following order: \n");
    printf("\t lowercase (f)<NOSPACE>(moves)  example: f2,3\n");
    printf("4. Unflaging is same as flagging just use uf instead of f.\n");
    printf("5. Rows and columns are from 1-9 and there are 10 MINES.\n");
    printf("6. You can exit the game anytime by pressing 'Ctrl + C'\n\n");

    // Taking user input if user agress to play or not
    char agree;
    do
    {
        printf("DO YOU WANT TO START THE GAME [y/N]? ");
        scanf(" %c", &agree);
        agree = tolower(agree);
    }
    while (agree != 'y' && agree != 'n');

    // Checking user's agreement
    switch (agree)
    {
        case 'y':
            begin = time(NULL);
            display_board();
            break;

        case 'n':
            main_menu();
            break;

        default:
            printf("Invalid Input");
    }
}

// First board to the game
void display_board(void)
{
    // Randomize seed for mines
    srand(time(NULL));
    done = 0;
    flag_count = 0;

    // Create the board and initialize 0 to all elements
    char board[SIZE][SIZE];
    char display[SIZE][SIZE];
    int placed = 0;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = '0';
        }
    }

    // Places mines_count number of mines to any positions
    while (placed < MINES_COUNT)
    {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if (board[row][col] != '*')
        {
            board[row][col] = '*';
            placed++;
        }
    }

    // Reads all the mines and assign the desired number to the the cell
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] != '*')
            {
                int mines = 0;
                for (int di = -1; di <= 1; di++)
                {
                    for (int dj = -1; dj <= 1; dj++)
                    {
                        int ni = i + di;
                        int nj = j + dj;
                        if (ni >= 0 && ni < SIZE && nj >= 0 && nj < SIZE)
                        {
                            if (board[ni][nj] == '*')
                            {
                                mines++;
                            }
                        }
                    }
                }
                board[i][j] = mines + '0';
            }
        }
    }

    // Display user side of board
    printf("\nSTART\n");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            display[i][j] = '-';
            printf("%c  ", display[i][j]);
        }
        printf("\n");
    }

    // Call to start the game
    start(board, display);
}

void moves(char move[M])
{
    // Check if user input of moves is correct or not
    int valid = 0;
    do
    {
        printf("\n[Score: %d] || [Flags: %d/10]", done * 3, 10 - flag_count);
        printf("\n Enter your move: ");
        scanf("%s", move);

        // Check if user is trying to reveal the box
        if (strlen(move) == 3 && isdigit(move[0]) && move[1] == ',' && isdigit(move[2]))
        {
            valid = 1;
        }

        // Check if user is trying to flag
        else if (move[0] == 'f' && strlen(move) == 4 && isdigit(move[1]) && move[2] == ',' &&
                 isdigit(move[3]))
        {
            valid = 1;
        }

        // Check if user is trying to unflag
        else if (move[0] == 'u' && move[1] == 'f' && strlen(move) == 5 && isdigit(move[2]) &&
                 move[3] == ',' && isdigit(move[4]))
        {
            valid = 1;
        }
    }
    while (!valid);
}

void start(char board[SIZE][SIZE], char display[SIZE][SIZE])
{
    // Play the game until all the boxes not having mines are explored
    while (done < (SIZE * SIZE) - MINES_COUNT)
    {
        // Calls to check user's move
        char move[M] = "";
        moves(move);
        if (move[0] != 'f' && move[0] != 'u')
        {
            // Reads user's move
            int row = (int) move[0] - '1';
            int col = (int) move[2] - '1';
            if (row < 0 || row > SIZE || col < 0 || col > SIZE)
            {
                printf("Invalid move! Out of range.\n");
                continue;
            }

            // Reveal the box if allowed
            if (display[row][col] != '-')
            {
                printf("\nMove already done.");
                continue;
            }

            // Decline trevealing flagged box
            else if (display[row][col] == 'F')
            {
                printf("\nThe box is flagged!");
                continue;
            }

            // End game when bomb is hit
            else if (board[row][col] == '*')
            {
                display[row][col] = board[row][col];
                for (int i = 0; i < SIZE; i++)
                {
                    for (int j = 0; j < SIZE; j++)
                    {
                        printf("%c  ", display[i][j]);
                    }
                    printf("\n");
                }
                printf("\n*BOOM* || *GAME OVER*\n");
                stop = time(NULL);

                // Update best scores
                update_best_score(done * 3);

                printf("\n[Best Score: %d]\n", get_best_score());
                printf("\n[Score: %d]\n", done * 3);
                printf("Time Played: %ld sec\n", stop - begin);

                // Ask if user want to play again
                char restart;
                do
                {
                    printf("DO YOU WANT TO RESTART THE GAME [y/N]? ");
                    scanf(" %c", &restart);
                    restart = tolower(restart);
                }
                while (restart != 'y' && restart != 'n');
                switch (restart)
                {
                    case 'y':
                        display_board();
                        break;

                    case 'n':
                        main_menu();
                        break;

                    default:
                        printf("Invalid Input");
                }
            }

            // Start new moves if allowed
            else
            {
                display[row][col] = board[row][col];
                for (int i = 0; i < SIZE; i++)
                {
                    for (int j = 0; j < SIZE; j++)
                    {
                        printf("%c  ", display[i][j]);
                    }
                    printf("\n");
                }
                done++;
            }
        }

        // Flag a box if user wants to
        else if (move[0] == 'f')
        {
            int row = (int) move[1] - '1';
            int col = (int) move[3] - '1';
            if (row < 0 || row > SIZE || col < 0 || col > SIZE)
            {
                printf("Invalid move! Out of range.\n");
                continue;
            }

            // Check if flag is allowed
            if (display[row][col] != 'F' && flag_count < 10)
            {
                display[row][col] = 'F';
                for (int i = 0; i < SIZE; i++)
                {
                    for (int j = 0; j < SIZE; j++)
                    {
                        printf("%c  ", display[i][j]);
                    }
                    printf("\n");
                }
                flag_count++;
            }
            else
            {
                printf("\nThe box cannot be flagged.\n");
            }
        }

        // Unflag if user wants to
        else
        {
            int row = (int) move[2] - '1';
            int col = (int) move[4] - '1';
            if (row < 0 || row > SIZE || col < 0 || col > SIZE)
            {
                printf("Invalid move! Out of range.\n");
                continue;
            }

            // Check if unflagging is allowed
            if (display[row][col] == 'F')
            {
                display[row][col] = '-';
                for (int i = 0; i < SIZE; i++)
                {
                    for (int j = 0; j < SIZE; j++)
                    {
                        printf("%c  ", display[i][j]);
                    }
                    printf("\n");
                }
                flag_count--;
            }
            else
            {
                printf("\nThe box isn't flagged to unflag.\n");
            }
        }
    }

    // Game winning window
    printf("*CONGRATULATIONS* YOU HAVE WON THE GAME\n");
    stop = time(NULL);
    int time_played = stop - begin;

    // Update best time and score
    update_best_score(done * 3);
    update_best_time(time_played);

    // Display the results
    printf("\n[Best Score: %d]", get_best_score());
    printf("\n[Best Time: %d]\n", get_best_time());
    printf("\n[Score: %d]\n", done * 3);
    printf("Time Played: %d sec\n", time_played);

    // Check if user wants to replay
    char restart;
    do
    {
        printf("DO YOU WANT TO RESTART THE GAME [y/N]? ");
        scanf(" %c", &restart);
        restart = tolower(restart);
    }
    while (restart != 'y' && restart != 'n');
    switch (restart)
    {
        case 'y':
            display_board();
            break;

        case 'n':
            main_menu();
            break;

        default:
            printf("Invalid Input");
    }
}
