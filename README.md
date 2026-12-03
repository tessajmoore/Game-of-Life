
# Conway's Game of Life

### Overview

For my final project, I chose to create an interactive version of Conway's Game of Life using C++ and SFML. The Game of Life is a simulation where cells on a grid live, die, or reproduce depending on the number of living cells around them.

I chose this project because I wanted to learn more about working with two-dimensional data structures and how they can be used in a simulation. I also wanted to create a GUI so that the user could interact with the data and see how their influence can create a dramatic change.

## Data Structure

The main data structure I used for this project is a two-dimensional vector.

```cpp
vector<vector<int>> board;
```

The vector represents the game board, where each element is either a 0 or a 1. A 0 represents a dead cell and a 1 represents a living cell.

I chose to use a two-dimensional vector because it allows me to access each cell using its row and column indexes. This makes it easier to check the surrounding cells and update the board.

When calculating the next generation, I use a copy of the board to store the updated values. This is important because changing a cell directly could affect the neighbor count of another cell that has not been updated yet.

Accessing an individual cell has a time complexity of O(1). Calculating the next generation has a time complexity of O(rows x columns) because the program has to go through every cell on the board.

## How the Game Works

Conway's Game of Life follows four rules:

- A living cell with fewer than two living neighbors dies.
- A living cell with two or three living neighbors survives.
- A living cell with more than three living neighbors dies.
- A dead cell with exactly three living neighbors becomes alive.

These rules are applied to every cell during each generation. Different starting arrangements of cells can create patterns that move, repeat, or stay the same.

## Features

- Start and pause the simulation
- Advance one generation at a time
- Adjust the simulation speed
- Click on individual cells to change their state
- Choose between six starting patterns: Random, Glider, Blinker, Block, Toad, and Pulsar
- View information about each starting pattern
- Switch between block and ASCII display modes
- Change the color of living cells
- View the current generation and population
- Clear the board and create custom patterns

## How to Run

I developed this project on Windows using Visual Studio Code, MSYS2, and SFML 3.

### Requirements

- C++17
- G++ compiler
- Make
- SFML 3

### Installation

Download and install [MSYS2](https://www.msys2.org/).

Open the MSYS2 UCRT64 terminal and run:

```bash
pacman -Syu
```

If prompted to close the terminal, reopen it and run the command again.

Install the required packages:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml make git
```

Clone the repository:

```bash
git clone https://github.com/tessajmoore/Game-of-Life.git
```

Navigate to the project folder:

```bash
cd Game-of-Life
```

Compile the project:

```bash
make
```

Run the program:

```bash
./gameoflife.exe
```

Make sure to run the program from the main project folder so that it can access the font in the assets folder.

## Controls

The simulation can be controlled using the buttons in the user interface or the following keyboard shortcuts:

- **Space:** Start or pause
- **Right Arrow:** Advance one generation
- **R:** Randomize the board
- **C:** Clear the board
- **Escape:** Close the information panel or exit the program

Clicking on a cell will change it from alive to dead or dead to alive.

## What I Learned

This project helped me get more comfortable working with two-dimensional vectors, nested loops, and classes in C++. One of the main things I learned was the importance of how and when data is updated within a data structure. Since each cell depends on its surrounding cells, I had to make sure that all of the calculations were based on the same generation of the board.

I also learned how to use SFML to create a graphical interface and connect it to the logic of my program. It was interesting to see how a relatively simple data structure and a few basic rules could create so many different patterns.
