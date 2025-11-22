#include <iostream>
#include <windows.h>
#include <fstream>
using namespace std;

void maze();
void xycord(int x, int y);
void playermove(int &px, int &py);
char getcharxy(short int x, short int y);
void ghostmove(int &gx, int &gy, bool &gmove);
void lives(int livex, int livey);
void scorecoord(int scorex, int scorey);
void logo();
void gameover();
void menu();
void saveScore(int score);
void displayHighScores();

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int main() {
    while (true) {
        menu(); // Display the menu
        char choice;
        cin >> choice;
        if (choice == '1') {
            system("cls");
            int px = 56, py = 8;
            int gx[6] = {18, 15, 59, 18, 30, 19};
            int gy[6] = {7, 11, 3, 20, 15, 17};
            int livesx = 15, livesy = 30;
            int livesLeft = 3;
            int scoresx = 15, scoresy = 31;
            int score = 0;
            bool gmove[6] = {true, true, true, true, true, true};

            system("color 0F"); // Black background with white text as default
            logo();
            Sleep(3000);
            system("cls");
            maze();

            while (true) {
                setColor(14); // Yellow for player
                xycord(px, py);
                cout << "P";

                if (GetAsyncKeyState(VK_DOWN)) {
                    char nextlocation = getcharxy(px, py + 1);
                    if (nextlocation == ' ' || nextlocation == '.' || nextlocation == 'O') {
                    	if (nextlocation == 'O') {
                        score=score+5;
                    }
                        xycord(px, py);
                        cout << " ";
                        py = py + 1;
                        xycord(px, py);
                        cout << "P";
                    }
                    if (nextlocation == 'G') {
                        livesLeft--;
                    }
                    if (nextlocation == '.') {
                        score++;
                    }
                    
                }

                if (GetAsyncKeyState(VK_UP)) {
                    char nextlocation = getcharxy(px, py - 1);
                    if (nextlocation == ' ' || nextlocation == '.' || nextlocation == 'O') {
                    	if (nextlocation == 'O') {
                        score=score+5;
                    }
                        xycord(px, py);
                        cout << " ";
                        py = py - 1;
                        xycord(px, py);
                        cout << "P";
                    }
                    if (nextlocation == 'G') {
                        livesLeft--;
                    }
                    if (nextlocation == '.') {
                        score++;
                    }
                    
                }

                if (GetAsyncKeyState(VK_RIGHT)) {
                    char nextlocation = getcharxy(px + 1, py);
                    if (nextlocation == ' ' || nextlocation == '.' || nextlocation == 'O') {
                    	if (nextlocation == 'O') {
                        score=score+5;
                    }
                        xycord(px, py);
                        cout << " ";
                        px = px + 1;
                        xycord(px, py);
                        cout << "P";
                    }
                    if (nextlocation == 'G') {
                        livesLeft--;
                    }
                    if (nextlocation == '.') {
                        score++;
                    }
                     
                }

                if (GetAsyncKeyState(VK_LEFT)) {
                    char nextlocation = getcharxy(px - 1, py);
                    if (nextlocation == ' ' || nextlocation == '.' ||nextlocation == 'O') {
                    	if (nextlocation == 'O') {
                        score=score+5;
                    }
                        xycord(px, py);
                        cout << " ";
                        px = px - 1;
                        xycord(px, py);
                        cout << "P";
                    }
                    if (nextlocation == 'G') {
                        livesLeft--;
                    }
                    if (nextlocation == '.') {
                        score++;
                    }
                    
                }

                for (int i = 0; i < 6; ++i) {
                    ghostmove(gx[i], gy[i], gmove[i]);
                }

                setColor(12); // Red for lives
                lives(livesx, livesy);
                cout << "Lives = " << livesLeft;

                setColor(14); // Yellow for score
                scorecoord(scoresx, scoresy);
                cout << "Score = " << score;

                // Display high scores below the score
                displayHighScores();

                if (livesLeft == 0) {
                    system("cls");
                    gameover();
                    saveScore(score); // Save score when game is over
                    Sleep(5000);
                    break;
                }

                Sleep( 100);
            }
        } else if (choice == '2') {
            system("cls");
            cout << "Exiting game. Goodbye!" << endl;
            break;
        } else {
            cout << "Invalid choice! Please select 1 or 2." << endl;
        }
    }

    return 0;
}

void maze() {
    setColor(9); // Blue for maze
    cout << " ###############################################################################################################      " << endl;
    cout << " #  .......................................................................................................... #    " << endl;
    cout << " #                                                  ##      ............     ##                                #     " << endl;
    cout << " #    ..............    ###################         ##      ............     ##       ################         #        " << endl;
    cout << " #    .......O......      ...............           ##      ............     ##       ################         #        " << endl;
    cout << " #  ..............................................#######.........O..........##................................#        " << endl;
    cout << " #   ..   ##   ................................................................................................#       " << endl;
    cout << " #   ..   ##   ................................................................##  ...  ##   .....  ##         #        " << endl;
    cout << " #   ..   ##   ..   ###############################   .....................    ##  ...       .....  ##         #        " << endl;
    cout << " #   ..   ##   ..   ###############################   ......######..............................  ##           #       " << endl;
    cout << " #   ..   ##   ........................ ##       ........       ##   .......................      ##           #       " << endl;
    cout << " #   ..   ##   ........................ ##       ........       ##   .......................                   #        " << endl;
    cout << " #   ..   ###############      ......   ##       ........       ##   .......................         ......... #        " << endl;
    cout << " #   ..   ###############      ......   ##       ........       ##                                   ......... #        " << endl;
    cout << " #   ................. ##      ..O...   ##       ........         #############                      ......... #       " << endl;
    cout << " #      ......O....    ##      ......   ##       ........         #############                      ......... #        " << endl;
    cout << " #      ...........    ##      .....................................................  ################         #       " << endl;
    cout << " #                     ##  .. ######################  ##### ............O...........  ################         #       " << endl;
    cout << " #      ...........    ##  .. ######################  ##### ........................      ##                   #      " << endl;
    cout << " #                     ##                                                ##         .....     ##      ....     #         " << endl;
    cout << " #      ...........    ##  .....    .     .   .  ....   ....  .          ##         .....     ##      ....     #         " << endl;
    cout << " #    ##########       ##    .     . .    ..  . .       .     .          ##         .....     ##      ....     #         " << endl;
    cout << " #     ........        ##    .    . . .   . . .  ....   ....  .          ##         .....     ##      ....     #         " << endl;
    cout << " #    ##########       ##    .   .     .  .  ..      .  .     .          ##         .....     ##      ....     #        " << endl;
    cout << " #                           .  .       . .   .   ...   ....  .....               #############       ##       #        " << endl;
    cout << " #                                     ##                                         #############                #        " << endl;
    cout << " #     ..............................  ##   .................................................................  #       " << endl;
    cout << " ###############################################################################################################       " << endl;
}

void xycord(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

char getcharxy(short int x, short int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    char buffer[1];
    DWORD dw;
    ReadConsoleOutputCharacter(GetStdHandle(STD_OUTPUT_HANDLE), buffer, 1, coord, &dw);
    return buffer[0];
}

void ghostmove(int &gx, int &gy, bool &gmove) {
    setColor(11); // Sky blue for ghost
    char nextLocation;
    if (gmove) {
        nextLocation = getcharxy (gx + 1, gy);
        if (nextLocation == ' ' || nextLocation == '.') {
            xycord(gx, gy);
            cout << (nextLocation == '.' ? "." : " ");
            gx++;
            xycord(gx, gy);
            cout << "G";
        }
        if (nextLocation == '#') gmove = false;
    } else {
        nextLocation = getcharxy(gx - 1, gy);
        if (nextLocation == ' ' || nextLocation == '.') {
            xycord(gx, gy);
            cout << (nextLocation == '.' ? "." : " ");
            gx--;
            xycord(gx, gy);
            cout << "G";
        }
        if (nextLocation == '#') gmove = true;
    }
}

void lives(int livex, int livey) {
    setColor(12); // Red for lives
    xycord(livex, livey);
    cout << "Lives: ";
}

void scorecoord(int scorex, int scorey) {
    setColor(14); // Yellow for score
    xycord(scorex, scorey);
    cout << "Score: ";
}

void logo() {
    setColor(9); // Blue for logo
    cout << " /$$$$$$$   /$$$$$$   /$$$$$$        /$$      /$$  /$$$$$$  /$$   /$$" << endl;
    cout << "| $$__  $$ /$$__  $$ /$$__  $$      | $$$    /$$$ /$$__  $$| $$$ | $$" << endl;
    cout << "| $$  \\ $$| $$  \\ $$| $$  \\__/      | $$$$  /$$$$| $$  \\ $$| $$$$| $$" << endl;
    cout << "| $$$$$$$/| $$$$$$$$| $$            | $$ $$/$$ $$| $$$$$$$$| $$ $$ $$" << endl;
    cout << "| $$____/ | $$__  $$| $$            | $$  $$$| $$| $$__  $$| $$  $$$$" << endl;
    cout << "| $$      | $$  | $$| $$    $$      | $$\\  $ | $$| $$  | $$| $$\\  $$$" << endl;
    cout << "| $$      | $$  | $$|  $$$$$$/      | $$ \\/  | $$| $$  | $$| $$ \\  $$" << endl;
    cout << "|__/      |__/  |__/ \\______/       |__/     |__/|__/  |__/|__/  \\__/" << endl;
}

void menu() {
     setColor(9); // Blue for menu
    cout << "==================================" << endl;
    cout << "        PACMAN GAME MENU          " << endl;
    cout << "==================================" << endl;
    cout << "1. Start Game" << endl;
    cout << "2. Exit" << endl;
    cout << "==================================" << endl;
    cout << "Enter your choice (1 or 2): ";
}

void gameover() {
    setColor(12); // Red for Game Over

    cout << "  ______                                            ______                                " << endl;
    cout << " /      \\                                          /      \\                               " << endl;
    cout << "/$$$$$$  |  ______   _____  ____    ______        /$$$$$$  | __     __  ______    ______  " << endl;
    cout << "$$ | _$$/  /      \\ /     \\/    \\  /      \\       $$ |  $$ |/  \\   /  |/      \\  /      \\ " << endl;
    cout << "$$ |/    | $$$$$$  |$$$$$$ $$$$  |/$$$$$$  |      $$ |  $$ |$$  \\ /$$//$$$$$$  |/$$$$$$  |" << endl;
    cout << "$$ |$$$$ | /    $$ |$$ | $$ | $$ |$$    $$ |      $$ |  $$ | $$  /$$/ $$    $$ |$$ |  $$/ " << endl;
    cout << "$$ \\__$$ |/$$$$$$$ |$$ | $$ | $$ |$$$$$$$$/       $$ \\__$$ |  $$ $$/  $$$$$$$$/ $$ |      " << endl;
    cout << "$$    $$/ $$    $$ |$$ | $$ | $$ |$$       |      $$    $$/    $$$/   $$       |$$ |      " << endl;
    cout << " $$$$$$/   $$$$$$$/ $$/  $$/  $$/  $$$$$$$/        $$$$$$/      $/     $$$$$$$/ $$/       " << endl;

}

void saveScore(int score) {
    const int MAX_SCORES = 1; // Maximum number of high scores to keep
    int scores[MAX_SCORES];
    int count = 0;
    int existingScore;

    // Read existing scores from the file
    ifstream inFile("highscores.txt");
    while (inFile >> existingScore && count < MAX_SCORES) {
        scores[count] = existingScore; // Store existing scores
        count++;
    }
    inFile.close();

    // Check if the new score is higher than the lowest score
    if (count < MAX_SCORES) {
        // If there's space, add the new score
        scores[count] = score;
        count++;
    } else {
        // If the new score is higher than the lowest score, replace it
        if (score > scores[MAX_SCORES - 1]) {
            scores[MAX_SCORES - 1] = score; // Replace the lowest score
        }
    }

    // Write the top scores back to the file
    ofstream outFile("highscores.txt");
    for (int i = 0; i < count; i++) {
        // Only write the scores that are valid
        if (i < MAX_SCORES) {
            outFile << scores[i] << endl;
        }
    }
    outFile.close();
}

void displayHighScores() {
    ifstream inFile("highscores.txt");
    int score;
    int count = 0;
    xycord(15, 32); // Set cursor to (15, 32)
    cout << "High Scores:";
    while (inFile >> score && count < 10) { // Display up to 10 high scores
        xycord(15, 33 + count); // Display each score below the header
        cout << score << endl; // Display each score
        count++;
    }
    inFile.close();
}