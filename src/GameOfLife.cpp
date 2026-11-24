#include "GameOfLife.h"
#include <iostream>
#include <cstdlib>

using namespace std;

// Constructor
GameOfLife::GameOfLife(int r, int c) {
    rows = r;
    cols = c;
    generation = 0;

    board = vector<vector<int>>(rows, vector<int>(cols, 0));
}

// Randomly fill the board
void GameOfLife::randomize() {
    generation = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Display the current board
void GameOfLife::display() {
    cout << "Generation: " << generation << endl;
    cout << "Living cells: " << countLivingCells() << endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == 1) {
                cout << "O ";
            }
            else {
                cout << ". ";
            }
        }

        cout << endl;
    }
}

// Change the state of a specific cell
void GameOfLife::setCell(int row, int col, int state) {
    if (row >= 0 && row < rows &&
        col >= 0 && col < cols &&
        (state == 0 || state == 1)) {

        board[row][col] = state;
    }
}

// Count the living neighbors around a cell
int GameOfLife::countNeighbors(int row, int col) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {

            // Do not count the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            int newRow = row + i;
            int newCol = col + j;

            // Make sure the neighbor is inside the board
            if (newRow >= 0 && newRow < rows &&
                newCol >= 0 && newCol < cols) {

                if (board[newRow][newCol] == 1) {
                    count++;
                }
            }
        }
    }

    return count;
}

// Update the board to the next generation
void GameOfLife::nextGeneration() {
    vector<vector<int>> newBoard = board;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            int neighbors = countNeighbors(i, j);

            if (board[i][j] == 1) {

                // Underpopulation or overpopulation
                if (neighbors < 2 || neighbors > 3) {
                    newBoard[i][j] = 0;
                }
            }
            else {

                // Reproduction
                if (neighbors == 3) {
                    newBoard[i][j] = 1;
                }
            }
        }
    }

    board = newBoard;
    generation++;
}

// Return the current generation
int GameOfLife::getGeneration() {
    return generation;
}

// Count all living cells
int GameOfLife::countLivingCells() {
    int count = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

// Reset the board
void GameOfLife::clear() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = 0;
        }
    }

    generation = 0;
}

// Return the number of rows
int GameOfLife::getRows() {
    return rows;
}

// Return the number of columns
int GameOfLife::getCols() {
    return cols;
}

// Return the state of a cell
int GameOfLife::getCell(int row, int col) {
    return board[row][col];
}