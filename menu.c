// Main menu of the game
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Self defined header file
#include "design.h"
#include "minesweeper.h"

// Function to take user's input of the desired game
void user_choice();

// Function to run user's desired game
void run_game(char);

void main_menu(void)
{
    // Display the menu of game
    printf("\n");
    print_design(100);
    char title[] = "=== COMMAND-LINE ARCADE ===";
    int len = strlen(title);
    printf("\n");
    print_design(len);

    printf("%s\n", title);
    print_design(len);
    printf("Minesweeper\n");
    print_design(len);
    printf("\n\n");

    // Take user input for playing game
    user_choice();
}

// Function defn to take user input
void user_choice()
{
    char choice;
    do
    {
        printf("WANT TO PLAY [y/N]? ");
        scanf("%c", &choice);
        choice = tolower(choice);
    }
    while (choice != 'y' && choice != 'n');

    // Call for the game
    run_game(choice);
}

// Function to run the game
void run_game(char choice)
{
    switch (choice)
    {
        case 'y':
            play_minesweeper();
            break;

        case 'n':
            break;

        default:
            printf("Invalid Input\n");
            printf("Choose between: 1, 2 or 3\n\n");
    }
}
