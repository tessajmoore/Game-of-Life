#include "GameOfLife.h"
#include "Visualizer.h"
#include <cstdlib>
#include <ctime>

int main() {

    srand(time(NULL));

    GameOfLife game(40, 60);

    game.randomize();

    Visualizer visualizer(15);

    visualizer.run(game);

    return 0;
}
