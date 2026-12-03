#ifndef GAMEOFLIFE_H
#define GAMEOFLIFE_H

#include <vector>

using namespace std;

class GameOfLife {
private:
    // Board dimensions and generation counter
    int rows;
    int cols;
    int generation;

    // Game board (0 = dead, 1 = alive)
    vector<vector<int>> board;

public:
    // Constructor
    GameOfLife(int r, int c);

    // Board operations
    void randomize();
    void display();
    void setCell(int row, int col, int state);
    int countNeighbors(int row, int col);
    void nextGeneration();
    int getGeneration();
    int countLivingCells();
    void clear();

    // Getter functions
    int getRows();
    int getCols();
    int getCell(int row, int col);
};

#endif
