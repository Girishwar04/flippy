#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

bool gameOver;
const int width = 40;
const int height = 20;
int birdX, birdY;
int score;
int pipeX[3], pipeY[3];

void Setup() {
    gameOver = false;
    birdX = 5;
    birdY = height / 2;
    score = 0;
    
    srand(time(0));

    // Initialize the pipes
    for (int i = 0; i < 3; i++) {
        pipeX[i] = width + (i * 15);
        pipeY[i] = rand() % (height - 6) + 3; // Random gap height
    }
}

void Draw() {
    // Clear the console and set the cursor position to 0,0 to avoid screen flickering
    system("cls");

    // Top border
    for (int i = 0; i < width + 2; i++) {
        cout << "#";
    }
    cout << endl;

    // Game area
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) {
                cout << "#";
            }

            // Draw the bird
            if (i == birdY && j == birdX) {
                cout << "O";
            } else {
                bool isPipe = false;
                for (int k = 0; k < 3; k++) {
                    // Draw the pipe or the gap
                    if (j == pipeX[k] && (i < pipeY[k] || i > pipeY[k] + 4)) {
                        cout << "|";
                        isPipe = true;
                        break;
                    }
                }
                if (!isPipe) {
                    cout << " ";
                }
            }

            if (j == width - 1) {
                cout << "#";
            }
        }
        cout << endl;
    }

    // Bottom border
    for (int i = 0; i < width + 2; i++) {
        cout << "#";
    }
    cout << endl;

    // Display score
    cout << "Score: " << score << endl;
    cout << "Press [Space] to jump, [X] to quit." << endl;
}

void Input() {
    // Check for keyboard hits
    if (_kbhit()) {
        switch (_getch()) {
            case ' ':
                birdY -= 2; // Jump up
                break;
            case 'x':
            case 'X':
                gameOver = true;
                break;
        }
    }
}

void Logic() {
    // Apply gravity
    birdY++;

    for (int i = 0; i < 3; i++) {
        pipeX[i]--;

        // Collision detection for the bird and the pipe
        if (birdX == pipeX[i]) {
            if (birdY < pipeY[i] || birdY > pipeY[i] + 4) {
                gameOver = true;
            } else {
                score++;
            }
        }

        // Reset the pipe when it leaves the left side of the screen
        if (pipeX[i] < 0) {
            pipeX[i] = width + 10;
            pipeY[i] = rand() % (height - 6) + 3;
        }
    }

    // Collision detection with borders
    if (birdY > height || birdY < 0) {
        gameOver = true;
    }

    // Game speed control
    Sleep(50);
}

int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
    }

    system("cls");
    cout << "========================================" << endl;
    cout << "               GAME OVER               " << endl;
    cout << "========================================" << endl;
    cout << "Your final score is: " << score << endl;
    cout << "========================================" << endl;

    return 0;
}