# COMMAN-LINE ARCADE

## Video Demo: https://youtu.be/Z7uSeYQw9O4

## Description:

### Introduction:

Welcome to **COMMAND-LINE ARCADE**, classic arcade experience brought to your terminals! This is C-implementation of timeless game **MINESWEEPER**, designed to run directly in a command line interface. The application provides an engaging and functional version of popular puzzle game, complete with structured menu, dynamic game board, and essential features like best score and time tracking and flagging. The entire program is contained of multiple modular C files and header files ensuring speration between menu, game logic, and utility functions for display formatting.

### Explanation:

This project focuses on being modular and easy to maintain. It’s neatly organized into multiple C source files with matching headers, each handling its own piece of functionality. The menu system, game logic, and utility functions for display and user interaction are all separated, making the code easier to understand, expand, and debug. This structure allows anyone to jump in, tweak the game, or add new features without getting lost in a single monolithic file.

The game itself captures the classic Minesweeper experience, with randomly placed mines, correct calculation of numbers on adjacent squares, and smooth flagging and unflagging mechanics. Players make moves using simple coordinate inputs, keeping the game accessible while still requiring strategic thinking. A text-based user interface with borders and highlighted headings, powered by custom utility functions, ensures the gameplay looks clean and organized.

A new addition to this version is file-based score and time tracking. Each game records the player’s score and completion time, and automatically updates the stored best score or fastest time if the current performance beats the previous records. These are saved in a scores.txt file, so even after closing the game, the high scores and best times persist. This adds a competitive edge and encourages players to improve with every game.

Whether revisiting Minesweeper for nostalgia or trying it out in a command-line environment for the first time, COMMAND-LINE ARCADE offers a polished, functional, and engaging take on the classic game. Its modular structure, thoughtful design, and persistent score tracking make it both an enjoyable game to play and an excellent example of organized C programming in practice.

### Core Features:

**1. Menu System:** A straight-forward, text-based menu allows the user to easily initiate or exit the application.<br>
**2. Classic Minesweeper Gameplay:** The core game logic follows the classic rules, featuring dynamically generated board and random placement of mines everytime.<br>
**3. Grids and Mines:** The game is played on a _9x9_ grid with _10_ randomly placed mines.<br>
**4. Coordinate-Based Moves:** Player interacts with the game board using _ROWS_ and _COLUMNS_.<br>
**5. Flagging and Unflagging:** Supports marking a potential mine with flag and remove the flags as well with a maximum limit of _10_ flags deployed at a time.<br>
**6. Time and Score Tracking:** Records and Display the totle time played for each game session and the score obtained by the player.<br>
**7. Game State Management:** Handles both game-over and game-won situations with an option to either restart the game or return back to the menu.<br>
**8. File Management:** It handles a file `score.txt` to keep track of best score and time.<br>

### Technology Used:

This project is implemented entirely in **C Programming Language**.
**Language:** C-programming language.<br>
**Tools:** Standard C Libraries (like ctype.h, stdio.h, stdlib.h, time.h, etc.), and self defined headers.<br>
**Compiler:** Tested with GCC.<br>

### Project Structure and Architecture:

The application employs a modular design, separating different functional aspects into dedicated files. This structure enhances maintainability, readability, and overall code organization.

**Design and Utility:** The `design.c` file contains the simple but effective print_design(int len) function, which is used to print a decorative border of hyphens (-) enclosed by plus signs (+). This function is crucial for creating the visually appealing, structured, and segmented text output for the menu and game headings, improving the overall aesthetic of the command-line interface.<br>
**Menu System:** The application starts execution in `main.c`, which immediately calls `main_menu()` from `menu.c`. The `main_menu()` function displays game title and introduces users with the game which on user agreement calls `play_minesweeper()` from `minesweeper.c`. The `play_minesweeper()` familiarizes the user with game rules immediately.<br>
**Game Logic:** This is the largest and most complex part of the application, managing all aspect of playing from the file `minesweeper.c`.<br>
_Game Setup_: `play_minesweeper()` function serves as a entry point to the game which on user agreement setup the game board by calling `display_board()` and returns `main_menu()` from `menu.c` on disagreement.<br>
_Board and Mines Placement_: `display_board()` first initializes a board and uses `srand(time(NULL))` to seed a random number generator, ensuring mines are random everytime. After mines are deployed, the function automatically assigns number of mines in adjascant cells to empty cells. Then `display_board()` display a board for user to see filles with '-' as hidden cells and calls `start()` function to start the game for player to move.<br>
_Move Validation_: The function `start()` calls `moves (char move[M])` function which is respondible for taking user move and validating each move. It checks all the conditions to know if the player is trying to reveal the cell, or flag or unflag the cell.<br>
_Main Game Loop_: The `start()` function contains a loop that repeats itself taking every move from user until the game stops either by hitting a mine or winning the game.<br>
_Score Keeping_: The function `update_best_score()` updates best score after every game if reuired and `update_best_time()` updates time after you win the game to keep track of min. time player took to complete the game. `get_best_score()` and `get_best_time()` are the functions called at the end of each game to display the best and current results of the player simultaneously. All of the _4_ functions are defined inside of the file `scores.c`.<br>

### Compilation and Execution:

**Compilation:** Storing all source file in same directory, the program can be compiled using GCC as:

```
gcc *.c -o arcade
```

**Execution:** Once compiled, run the executable in the terminal as:

```
./arcade
```

### How to Play?

**1.** Run the executable `./arcade` in the terminal.<br>
**2.** Follow the instructions as prompted.<br>
**3.** Play the game as per the rules and enjoy.<br>

### Challenges

During this project, I faced challenges in validating user input and ensuring all moves were handled correctly, including flagging and unflagging. Implementing random mine placement while correctly calculating adjacent numbers was tricky. Designing a modular structure with separate files for menu, game logic, and utilities required careful planning. Additionally, creating a clear and user-friendly command-line interface with borders and headings was challenging but improved the overall gameplay experience.
Along with this it was quite difficult at fist to find the logic to keep track of best time and score in the text file and update it regularly.
