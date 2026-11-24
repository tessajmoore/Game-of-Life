#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <SFML/Graphics.hpp>
#include "GameOfLife.h"

class Visualizer {
private:
    int cellSize;

public:
    Visualizer(int size);

    void run(GameOfLife& game);
};

#endif