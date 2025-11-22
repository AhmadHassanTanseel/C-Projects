#include <iostream>
#include <windows.h> // to use clearscreen function
#include <ctime> // to use rand() function
#include <cmath> //to use abs function
using namespace std;

// Maze dimensions
const int ROWS = 10;
const int COLS = 10;

// Symbols in the maze
const char WALL = '#';
const char EMPTY = ' ';
const char PLAYER = 'P';
const char EXIT = 'E';
const char ENEMY1 = 'G'; // Guard: Moves randomly
const char ENEMY2 = 'C'; // Chaser: Moves toward the player
const char ENEMY3 = 'T'; // Teleporter: Randomly teleports

// Function to display the maze
void displayMaze(char maze[ROWS][COLS], int playerRow, int playerCol) {
    system("cls"); // Clear the console
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (abs(playerRow - i) <= 1 && abs(playerCol - j) <= 1) {
                cout << maze[i][j] << ' ';
            } else {
                cout << '.' << ' ';
            }
        }
        cout << '\n';
    }
    cout << '\n';
}

// Function to generate a random maze
void generateMaze(char maze[ROWS][COLS], int &playerRow, int &playerCol, int &exitRow, int &exitCol, 
                  int &enemy1Row, int &enemy1Col, int &enemy2Row, int &enemy2Col, int &enemy3Row, int &enemy3Col) {
    srand(static_cast<unsigned>(time(0)));

    // Fill the maze with walls and create random paths
    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            maze[i][j] = (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) ? WALL : (rand() % 3 != 0 ? EMPTY : WALL);

    // Place the player and exit
    playerRow = 1; playerCol = 1; maze[playerRow][playerCol] = PLAYER;
    exitRow = ROWS - 2; exitCol = COLS - 2; maze[exitRow][exitCol] = EXIT;

    // Place enemies
    for (int i = 0; i < 3; ++i) {
        int enemyRow, enemyCol;
        do {
            enemyRow = rand() % (ROWS - 2) + 1;
            enemyCol = rand() % (COLS - 2) + 1;
        } while (maze[enemyRow][enemyCol] != EMPTY);
        maze[enemyRow][enemyCol] = (i == 0) ? ENEMY1 : (i == 1) ? ENEMY2 : ENEMY3;
        if (i == 0) { enemy1Row = enemyRow; enemy1Col = enemyCol; }
        else if (i == 1) { enemy2Row = enemyRow; enemy2Col = enemyCol; }
        else { enemy3Row = enemyRow; enemy3Col = enemyCol; }
    }
}

// Function to move enemies
void moveGuard(char maze[ROWS][COLS], int &row, int &col) {
    int direction = rand() % 4;
    int newRow = row + (direction == 0 ? -1 : direction == 1 ? 1 : 0);
    int newCol = col + (direction == 2 ? -1 : direction == 3 ? 1 : 0);
    if (maze[newRow][newCol] == EMPTY) {
        maze[row][col] = EMPTY;
        row = newRow; col = newCol;
        maze[row][col] = ENEMY1;
    }
}

void moveChaser(char maze[ROWS][COLS], int &row, int &col, int playerRow, int playerCol) {
    int newRow = row + (playerRow > row ? 1 : playerRow < row ? -1 : 0);
    int newCol = col + (playerCol > col ? 1 : playerCol < col ? -1 : 0);
    if (maze[newRow][newCol] == EMPTY) {
        maze[row][col] = EMPTY;
        row = newRow; col = newCol;
        maze[row][col] = ENEMY2;
    }
}

void teleport(char maze[ROWS][COLS], int &row, int &col) {
    maze[row][col] = EMPTY;
    do {
        row = rand() % (ROWS - 2) + 1;
        col = rand() % (COLS - 2) + 1;
    } while (maze[row][col] != EMPTY);
    maze[row][col] = ENEMY3;
}

bool movePlayer(char maze[ROWS][COLS], int &playerRow, int &playerCol, char move) {
    int newRow = playerRow + (move == 'w' ? -1 : move == 's' ? 1 : 0);
    int newCol = playerCol + (move == 'a' ? -1 : move == 'd' ? 1 : 0);

    if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS && maze[newRow][newCol] != WALL) {
        maze[playerRow][playerCol] = EMPTY;
        playerRow = newRow; playerCol = newCol;
        maze[playerRow][playerCol] = PLAYER;
        return true;
    }
    cout << "Invalid move!\n";
    return false;
}

void displayGameOver() {
    cout << "====================\n";
    cout << "      GAME OVER     \n";
    cout << "====================\n";
}

void displayLogo() {
    cout << "====================\n";
    cout << "   WELCOME TO THE   \n";
    cout << "      SHADOW MAZE   \n";
    cout << "====================\n";
}

void startMenu() {
    displayLogo();
    cout << "Press Enter to start the game...\n";
    cin.ignore();
    cin.get();
}

int main() {
    char maze[ROWS][COLS];
    int playerRow, playerCol, exitRow, exitCol;
    int enemy1Row, enemy1Col, enemy2Row, enemy2Col, enemy3Row, enemy3Col;

    startMenu();
    generateMaze(maze, playerRow, playerCol, exitRow, exitCol, enemy1Row, enemy1Col, enemy2Row, enemy2Col, enemy3Row, enemy3Col);

    while (true) {
        displayMaze(maze, playerRow, playerCol);


        if (playerRow == exitRow && playerCol == exitCol) {
            cout << "Congratulations! You found the exit!\n";
            break;
        }

        if ((playerRow == enemy1Row && playerCol == enemy1Col) ||
            (playerRow == enemy2Row && playerCol == enemy2Col) ||
            (playerRow == enemy3Row && playerCol == enemy3Col)) {
            displayGameOver();
            break;
        }

        cout << "Enter your move (w/a/s/d): ";
        char move;
        cin >> move;

        movePlayer(maze, playerRow, playerCol, move);
        moveGuard(maze, enemy1Row, enemy1Col);
        moveChaser(maze, enemy2Row, enemy2Col, playerRow, playerCol);
        teleport(maze, enemy3Row, enemy3Col);
    }

    return 0;
}