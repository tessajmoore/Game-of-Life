#include "GameOfLife.h"
#include "Visualizer.h"
#include <cstdlib>
#include <ctime>

int main() {

    // Seed the random number generator using the current time
    srand(time(NULL));

    // Create a game board with 50 rows and 60 columns
    GameOfLife game(50, 60);

    // Randomly fill the board with living and dead cells
    game.randomize();

    // Create the visualizer with a cell size of 15 pixels
    Visualizer visualizer(15);

    // Start the graphical simulation
    visualizer.run(game);

    return 0;
}
