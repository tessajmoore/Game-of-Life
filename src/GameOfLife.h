#ifndef GAMEOFLIFE_H
#define GAMEOFLIFE_H

#include <vector>

using namespace std;

class GameOfLife {
private:
    int rows;
    int cols;
    int generation;

    vector<vector<int>> board;

public:
    GameOfLife(int r, int c);

    void randomize();
    void display();
    void setCell(int row, int col, int state);
    int countNeighbors(int row, int col);
    void nextGeneration();
    int getGeneration();
    int countLivingCells();
    void clear();

    int getRows();
    int getCols();
    int getCell(int row, int col);
};

#endif
