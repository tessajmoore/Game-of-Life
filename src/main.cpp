#include "GameOfLife.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

using namespace std;

int main() {
    srand(time(NULL));

    int rows;
    int cols;
    int generations;
    int choice;

    cout << "Conway's Game of Life" << endl;
    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (!cin || rows < 5 || cols < 5) {
        cout << "Board must be at least 5 by 5." << endl;
        return 1;
    }

    GameOfLife game(rows, cols);

    cout << "\nChoose a starting pattern:" << endl;
    cout << "1. Random" << endl;
    cout << "2. Glider" << endl;
    cout << "3. Blinker" << endl;
    cout << "4. Block" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (!cin) {
        return 1;
    }

    if (choice == 1) {
        game.randomize();
    }
    else if (choice == 2) {
        game.setCell(0, 1, 1);
        game.setCell(1, 2, 1);
        game.setCell(2, 0, 1);
        game.setCell(2, 1, 1);
        game.setCell(2, 2, 1);
    }
    else if (choice == 3) {
        game.setCell(2, 1, 1);
        game.setCell(2, 2, 1);
        game.setCell(2, 3, 1);
    }
    else if (choice == 4) {
        game.setCell(1, 1, 1);
        game.setCell(1, 2, 1);
        game.setCell(2, 1, 1);
        game.setCell(2, 2, 1);
    }
    else {
        cout << "Invalid choice." << endl;
        return 1;
    }

    cout << "Enter number of generations: ";
    cin >> generations;

    if (!cin || generations < 0) {
        cout << "Invalid number of generations." << endl;
        return 1;
    }

    for (int i = 0; i <= generations; i++) {

        // Clear the terminal
        cout << "\033[2J\033[H";

        game.display();

        if (game.countLivingCells() == 0) {
            cout << "All cells have died." << endl;
            break;
        }

        if (i < generations) {
            this_thread::sleep_for(
                chrono::milliseconds(300)
            );

            game.nextGeneration();
        }
    }

    cout << "Simulation complete." << endl;

    return 0;
}
