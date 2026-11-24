#include "Visualizer.h"
#include <string>

// Constructor
Visualizer::Visualizer(int size) {
    cellSize = size;
}

// Run the graphical simulation
void Visualizer::run(GameOfLife& game) {

    unsigned int width = game.getCols() * cellSize;
    unsigned int height = game.getRows() * cellSize;

    // Create the window
    sf::RenderWindow window(
        sf::VideoMode({width, height}),
        "Conway's Game of Life",
        sf::Style::Titlebar | sf::Style::Close
    );

    window.setFramerateLimit(60);

    sf::Clock clock;

    bool paused = true;

    float delay = 0.2f;

    // Create a square for drawing cells
    sf::RectangleShape cell(
        sf::Vector2f(cellSize - 1, cellSize - 1)
    );

    while (window.isOpen()) {

        // Handle user input
        while (auto event = window.pollEvent()) {

            // Close the window
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Handle keyboard input
            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>()) {

                // Pause or resume
                if (key->code == sf::Keyboard::Key::Space) {
                    paused = !paused;
                }

                // Randomize the board
                if (key->code == sf::Keyboard::Key::R) {
                    game.randomize();
                }

                // Clear the board
                if (key->code == sf::Keyboard::Key::C) {
                    game.clear();
                }

                // Advance one generation
                if (key->code == sf::Keyboard::Key::Right) {
                    paused = true;
                    game.nextGeneration();
                }

                // Close the window
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }

            // Handle mouse input
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>()) {

                if (mouse->button == sf::Mouse::Button::Left) {

                    int col = mouse->position.x / cellSize;
                    int row = mouse->position.y / cellSize;

                    if (mouse->position.x >= 0 &&
                        mouse->position.y >= 0 &&
                        row < game.getRows() &&
                        col < game.getCols()) {

                        if (game.getCell(row, col) == 1) {
                            game.setCell(row, col, 0);
                        }
                        else {
                            game.setCell(row, col, 1);
                        }
                    }
                }
            }
        }

        if (!window.isOpen()) {
            break;
        }

        // Update the game automatically
        if (!paused &&
            clock.getElapsedTime().asSeconds() >= delay) {

            game.nextGeneration();
            clock.restart();
        }

        // Clear the window
        window.clear(sf::Color::Black);

        // Draw every cell
        for (int i = 0; i < game.getRows(); i++) {
            for (int j = 0; j < game.getCols(); j++) {

                cell.setPosition(
                    sf::Vector2f(j * cellSize, i * cellSize)
                );

                if (game.getCell(i, j) == 1) {
                    cell.setFillColor(sf::Color(80, 200, 120));
                }
                else {
                    cell.setFillColor(sf::Color(30, 30, 30));
                }

                window.draw(cell);
            }
        }

        // Display generation information
        window.setTitle(
            "Game of Life | Generation: " +
            std::to_string(game.getGeneration()) +
            " | Population: " +
            std::to_string(game.countLivingCells()) +
            (paused ? " | Paused" : " | Running")
        );

        // Display the completed frame
        window.display();
    }
}