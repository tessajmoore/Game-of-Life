
# Conway's Game of Life

### Overview

For my final project, I chose to create an interactive version of Conway's Game of Life using C++ and SFML. The Game of Life is a simulation where cells on a grid live, die, or reproduce depending on the number of living cells around them.

I chose this project because I wanted to learn more about working with two-dimensional data structures and how they can be used in a simulation. I also wanted to create a GUI so that the user could interact with the data and see how their influence can have a dramatic impact on a system.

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

### ASCII Display Mode

I added an ASCII display mode as another way to visualize the simulation. Instead of representing living cells as solid blocks, this mode uses different symbols and colors based on how many living neighbors each cell has.

Each possible neighbor count has its own symbol:

| Living Neighbors | Symbol |
| --- | --- |
| 0 | `+` |
| 1 | `*` |
| 2 | `#` |
| 3 | `@` |
| 4 | `$` |
| 5 | `%` |
| 6 | `&` |
| 7 | `!` |
| 8 | `=` |

The colors are also determined by the number of living neighbors:

- Light blue: 0 or 1 living neighbors (underpopulation)
- User-selected color: 2 living neighbors (survival)
- Yellow: 3 living neighbors (survival)
- Light cream: 4 or more living neighbors (overpopulation)
- Dark gray dots: Dead cells

The symbols and colors are not randomly selected. They change as the number of living neighbors changes throughout the simulation.

I wanted this display mode to be more visually interesting while also giving the user more information about why certain cells survive or die. Switching between display modes only changes how the data is displayed and does not affect the actual rules of the simulation.


## Visual Walkthrough

### Interface

The interface allows the user to interact with the simulation, select starting patterns, adjust the speed, and customize the appearance of the game board.

![Main Interface](Demo/Main_Interface.png)

### Video Demonstrations

I've included two screen recordings to demonstrate how the application works without requiring installation.

- [Demo 1 - ASCII Display Mode](Demo/Demo_1.mp4)
- [Demo 2 - Simulation and Interface](Demo/Demo_2.mp4)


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

### Setting Up the PATH (Windows)

If you are using the PowerShell terminal in Visual Studio Code, you may need to add MSYS2 to your PATH so that Windows can find the compiler, make commands, and SFML libraries.

To permanently set up the PATH:

1. Search for "Edit environment variables for your account" in the Windows Start menu.
2. Select Path under User variables and click Edit.
3. Click New and add the following two paths:
   - `C:\msys64\ucrt64\bin`
   - `C:\msys64\usr\bin`
4. Click OK to save the changes.
5. Completely close and reopen Visual Studio Code.

These paths assume that MSYS2 was installed in its default location.

To check that everything is working, open a new PowerShell terminal and run:

```powershell
make --version
g++ --version
```

If both commands work, the PATH has been set up correctly.

You can also temporarily set the PATH for your current PowerShell session by running:

```powershell
$env:Path += ";C:\msys64\ucrt64\bin;C:\msys64\usr\bin"
```

However, this command will need to be run again each time a new terminal session is opened.

Setting up the PATH is not necessary if you are using the MSYS2 UCRT64 terminal directly.

### Compiling and Running the Project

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

Run the program using the MSYS2 UCRT64 terminal:

```bash
./gameoflife.exe
```

If you are using PowerShell in Visual Studio Code instead, run:

```powershell
.\gameoflife.exe
```

If you need to clean and rebuild the project, run:

```bash
make clean
make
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

## Challenges

One of the main challenges I encountered was figuring out how to update the board without affecting the calculations of other cells during the same generation. I solved this by creating a copy of the two-dimensional vector to store the updated values before replacing the original board.

Another challenge was connecting the graphical interface to the simulation. I had to make sure that the coordinates of the buttons matched the areas where mouse clicks were detected. I also had to figure out how to resize the window when opening and closing the pattern information panel without affecting the game board.

Setting up SFML and getting the project to compile on Windows was also a learning experience. I had to learn how to install external libraries, configure environment variables, and use a Makefile to compile multiple C++ files together.

Creating the ASCII display mode was another interesting challenge because I wanted the symbols and colors to represent actual information about the cells rather than just being randomly selected. I accomplished this by using the number of living neighbors to determine how each living cell is displayed.

## What I Learned

This project helped me get more comfortable working with two-dimensional vectors, nested loops, and classes in C++. One of the main things I learned was the importance of how and when data is updated within a data structure. Since each cell depends on its surrounding cells, I had to make sure that all of the calculations were based on the same generation of the board.

I also learned how to use SFML to create a graphical interface and connect it to the logic of my program. It was interesting to see how a relatively simple data structure and a few basic rules could create so many different patterns.

Another important part of this project was learning how to design a basic user interface. I learned how to create interactive buttons, handle mouse and keyboard input, organize controls, and display information in a way that is easy for the user to understand. I also learned how important things like spacing, colors, and button placement are when designing an interface.

Creating the two different display modes helped me understand how the same data structure can be represented visually in different ways without changing the actual data or logic behind it. Overall, this project gave me experience not only with implementing a data structure but also with building an interactive application around it.
