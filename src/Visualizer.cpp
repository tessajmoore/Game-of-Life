#include "Visualizer.h"
#include <iostream>

using namespace std;

// Constructor
Visualizer::Visualizer(int size) {
    cellSize = size;
    panelWidth = 220;
    speed = 5;
    infoPanelWidth = 320;
}

// Draw a button
void Visualizer::drawButton(sf::RenderWindow& window,
                            const sf::Font& font,
                            string label,
                            int x, int y,
                            int width, int height) {

    sf::RectangleShape button(
        sf::Vector2f(width, height)
    );

    button.setPosition(sf::Vector2f(x, y));
    button.setFillColor(sf::Color(45, 55, 50));
    button.setOutlineColor(sf::Color(80, 100, 90));
    button.setOutlineThickness(1);

    window.draw(button);

    sf::Text text(font, label, 16);

    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();

    text.setPosition(sf::Vector2f(
        x + (width - bounds.size.x) / 2
            - bounds.position.x,
        y + (height - bounds.size.y) / 2
            - bounds.position.y
    ));

    window.draw(text);
}

// Check if a button was clicked
bool Visualizer::buttonClicked(int mouseX, int mouseY,
                               int x, int y,
                               int width, int height) {

    return mouseX >= x &&
           mouseX < x + width &&
           mouseY >= y &&
           mouseY < y + height;
}

// Load a starting pattern
void Visualizer::loadPattern(GameOfLife& game,
                             int pattern) {

    game.clear();

    int row = game.getRows() / 2;
    int col = game.getCols() / 2;

    // Random
    if (pattern == 1) {
        game.randomize();
    }

    // Glider
    else if (pattern == 2) {
        game.setCell(row, col + 1, 1);
        game.setCell(row + 1, col + 2, 1);
        game.setCell(row + 2, col, 1);
        game.setCell(row + 2, col + 1, 1);
        game.setCell(row + 2, col + 2, 1);
    }

    // Blinker
    else if (pattern == 3) {
        game.setCell(row, col - 1, 1);
        game.setCell(row, col, 1);
        game.setCell(row, col + 1, 1);
    }

    // Block
    else if (pattern == 4) {
        game.setCell(row, col, 1);
        game.setCell(row, col + 1, 1);
        game.setCell(row + 1, col, 1);
        game.setCell(row + 1, col + 1, 1);
    }

    // Toad
    else if (pattern == 5) {
        game.setCell(row, col, 1);
        game.setCell(row, col + 1, 1);
        game.setCell(row, col + 2, 1);

        game.setCell(row + 1, col - 1, 1);
        game.setCell(row + 1, col, 1);
        game.setCell(row + 1, col + 1, 1);
    }

    // Pulsar
    else if (pattern == 6) {

        int outer[] = {-6, -1, 1, 6};
        int inner[] = {-4, -3, -2, 2, 3, 4};

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 6; j++) {

                game.setCell(
                    row + outer[i],
                    col + inner[j], 1
                );

                game.setCell(
                    row + inner[j],
                    col + outer[i], 1
                );
            }
        }
    }
}

// Resize the window when the information panel opens or closes
void Visualizer::resizeWindow(sf::RenderWindow& window,
                              int width, int height) {

    window.setSize(sf::Vector2u(width, height));

    window.setView(sf::View(sf::FloatRect(
        sf::Vector2f(0, 0),
        sf::Vector2f(width, height)
    )));
}

// Display information in the right-side panel
void Visualizer::drawPatternInfo(sf::RenderWindow& window,
                                 const sf::Font& font,
                                 int pattern,
                                 int x,
                                 int height) {

    string names[] = {
        "Random",
        "Glider",
        "Blinker",
        "Block",
        "Toad",
        "Pulsar"
    };

    string types[] = {
        "Random Population",
        "Spaceship",
        "Period 2 Oscillator",
        "Still Life",
        "Period 2 Oscillator",
        "Period 3 Oscillator"
    };

    string descriptions[] = {
        "Randomly fills the board with\n"
        "living and dead cells. The\n"
        "resulting patterns are\n"
        "unpredictable.",

        "A pattern made of five living\n"
        "cells that moves diagonally\n"
        "by one cell every four\n"
        "generations.",

        "An oscillator that alternates\n"
        "between a horizontal and\n"
        "vertical line. It repeats\n"
        "every two generations.",

        "A still life made of four\n"
        "living cells. It remains\n"
        "unchanged unless disturbed\n"
        "by other living cells.",

        "A six-cell oscillator that\n"
        "alternates between two shapes.\n"
        "It repeats every two\n"
        "generations.",

        "A larger oscillator made of\n"
        "48 living cells. It repeats\n"
        "its original shape every\n"
        "three generations."
    };

    // Draw information panel background
    sf::RectangleShape panel(
        sf::Vector2f(infoPanelWidth, height)
    );

    panel.setPosition(sf::Vector2f(x, 0));
    panel.setFillColor(sf::Color(32, 42, 36));

    window.draw(panel);

    // Draw a divider between the two panels
    sf::RectangleShape divider(
        sf::Vector2f(2, height)
    );

    divider.setPosition(sf::Vector2f(x, 0));
    divider.setFillColor(sf::Color(80, 100, 90));

    window.draw(divider);

    // Pattern name
    sf::Text title(font, names[pattern], 26);

    title.setPosition(sf::Vector2f(x + 20, 20));
    title.setFillColor(sf::Color(80, 200, 120));

    window.draw(title);

    // Pattern classification
    sf::Text type(font, types[pattern], 16);

    type.setPosition(sf::Vector2f(x + 20, 65));
    type.setFillColor(sf::Color(160, 180, 170));

    window.draw(type);

    // Pattern description
    sf::Text description(
        font, descriptions[pattern], 18
    );

    description.setPosition(
        sf::Vector2f(x + 20, 110)
    );

    description.setFillColor(sf::Color::White);

    window.draw(description);

    // Close button
    drawButton(window, font, "Close",
               x + 20, height - 50,
               infoPanelWidth - 40, 30);
}

// Run the visualizer
void Visualizer::run(GameOfLife& game) {

    int boardWidth = game.getCols() * cellSize;
    int boardHeight = game.getRows() * cellSize;

    unsigned int width = boardWidth + panelWidth;
    unsigned int height = boardHeight;

    sf::RenderWindow window(
        sf::VideoMode({width, height}),
        "Conway's Game of Life",
        sf::Style::Titlebar | sf::Style::Close
    );

    window.setFramerateLimit(60);

    // Load the font
    sf::Font font;

    if (!font.openFromFile("assets/PlayfairDisplay-VariableFont_wght.ttf")) {
        cout << "Could not load font." << endl;
        return;
    }

    sf::Clock clock;

    bool paused = true;

    int selectedInfo = -1;

    // Appearance settings
    bool asciiMode = false;
    int selectedColor = 1;

    sf::Color colors[] = {
        sf::Color(239, 83, 80),     // Red
        sf::Color(80, 200, 120),    // Green
        sf::Color(255, 191, 0),     // Amber
        sf::Color(66, 149, 239),    // Blue
        sf::Color(180, 120, 237)    // Purple
    };

    string colorNames[] = {
        "Red", "Green", "Amber", "Blue", "Purple"
    };

    sf::Text cellText(font, "#", cellSize);
    cellText.setStyle(sf::Text::Bold);

    int buttonX = boardWidth + 20;
    int buttonWidth = panelWidth - 40;
    int buttonHeight = 30;

    string patternNames[] = {
        "Random",
        "Glider",
        "Blinker",
        "Block",
        "Toad",
        "Pulsar"
    };

    sf::RectangleShape cell(
        sf::Vector2f(cellSize - 1, cellSize - 1)
    );

    while (window.isOpen()) {

        // Handle events
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Keyboard controls
            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>()) {

                // Escape closes the information panel first
                if (selectedInfo != -1 &&
                    key->code == sf::Keyboard::Key::Escape) {

                    selectedInfo = -1;

                    resizeWindow(window,
                                 boardWidth + panelWidth,
                                 height);

                    continue;
                }

                if (key->code == sf::Keyboard::Key::Space) {
                    paused = !paused;
                }

                if (key->code == sf::Keyboard::Key::Right) {
                    paused = true;
                    game.nextGeneration();
                }

                if (key->code == sf::Keyboard::Key::R) {
                    paused = true;
                    loadPattern(game, 1);
                }

                if (key->code == sf::Keyboard::Key::C) {
                    paused = true;
                    game.clear();
                }

                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }

            // Mouse controls
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>()) {

                if (mouse->button == sf::Mouse::Button::Left) {

                    int x = mouse->position.x;
                    int y = mouse->position.y;

                    // Close the information panel
                    if (selectedInfo != -1) {

                        if (buttonClicked(x, y,
                                          boardWidth + panelWidth + 20,
                                          height - 50,
                                          infoPanelWidth - 40, 30)) {

                            selectedInfo = -1;

                            resizeWindow(window,
                                         boardWidth + panelWidth,
                                         height);

                            continue;
                        }
                    }

                    // Click on the game board
                    if (x >= 0 && x < boardWidth &&
                        y >= 0 && y < boardHeight) {

                        int row = y / cellSize;
                        int col = x / cellSize;

                        if (game.getCell(row, col) == 1) {
                            game.setCell(row, col, 0);
                        }
                        else {
                            game.setCell(row, col, 1);
                        }
                    }

                    // Start or pause
                    if (buttonClicked(x, y, buttonX, 50,
                                    buttonWidth, buttonHeight)) {
                        paused = !paused;
                    }

                    // Next generation
                    if (buttonClicked(x, y, buttonX, 90,
                                    buttonWidth, buttonHeight)) {
                        paused = true;
                        game.nextGeneration();
                    }

                    // Decrease speed
                    if (buttonClicked(x, y, buttonX, 165,
                                    80, buttonHeight)) {

                        if (speed > 1) {
                            speed--;
                        }
                    }

                    // Increase speed
                    if (buttonClicked(x, y, buttonX + 100, 165,
                                    80, buttonHeight)) {

                        if (speed < 20) {
                            speed++;
                        }
                    }

                    // Starting pattern buttons
                    for (int i = 0; i < 6; i++) {

                    if (buttonClicked(x, y,
                                    buttonX,
                                    250 + i * 40,
                                    buttonWidth - 40,
                                    buttonHeight)) {

                        paused = true;
                        loadPattern(game, i + 1);

                        // Update the information panel if it is already open
                        if (selectedInfo != -1) {
                            selectedInfo = i;
                        }
                    }

                        // Information button
                        if (buttonClicked(x, y,
                                          buttonX + buttonWidth - 30,
                                          250 + i * 40,
                                          30,
                                          buttonHeight)) {

                            // Close the panel if the same button is clicked
                            if (selectedInfo == i) {

                                selectedInfo = -1;

                                resizeWindow(window,
                                             boardWidth + panelWidth,
                                             height);
                            }

                            // Open the panel or change the selected pattern
                            else {

                                selectedInfo = i;

                                resizeWindow(window,
                                             boardWidth + panelWidth
                                             + infoPanelWidth,
                                             height);
                            }
                        }
                    }

                    // Appearance controls
                    if (buttonClicked(x, y, buttonX, 535, 85, 28)) {
                        asciiMode = false;
                    }

                    if (buttonClicked(x, y, buttonX + 95, 535, 85, 28)) {
                        asciiMode = true;
                    }

                    // Select a cell color
                    for (int i = 0; i < 5; i++) {
                        if (buttonClicked(x, y,
                                        buttonX + i * 36,
                                        580, 32, 38)) {

                            selectedColor = i;
                        }
                    }

                    // Clear board
                    if (buttonClicked(x, y, buttonX, 645,
                                    buttonWidth, buttonHeight)) {

                        paused = true;
                        game.clear();
                    }
                }
            }
        }

        if (!window.isOpen()) {
            break;
        }

        // Update the simulation
        float delay = 1.0f / speed;

        if (!paused &&
            clock.getElapsedTime().asSeconds() >= delay) {

            game.nextGeneration();
            clock.restart();
        }

        window.clear(sf::Color::Black);

        // Draw the game board
        for (int i = 0; i < game.getRows(); i++) {
            for (int j = 0; j < game.getCols(); j++) {

                cell.setPosition(
                    sf::Vector2f(j * cellSize, i * cellSize)
                );

                // ASCII display mode
                if (asciiMode) {

                    bool alive = game.getCell(i, j) == 1;

                    // Choose a symbol based on the number of living neighbors
                    if (alive) {
                        int neighbors = 0;
                        for (int r = -1; r <= 1; r++) {
                            for (int c = -1; c <= 1; c++) {
                                if (r == 0 && c == 0) {
                                    continue;
                                }
                                int row = i + r;
                                int col = j + c;
                                if (row >= 0 && row < game.getRows() &&
                                    col >= 0 && col < game.getCols()) {
                                    neighbors += game.getCell(row, col);
                                }
                            }
                        }

                        string symbols[] = {
                            "+", "*", "#", "@", "$", "%", "&", "!", "="
                        };
                        cellText.setString(symbols[neighbors]);

                        if (neighbors <= 1) {
                            cellText.setFillColor(sf::Color(100, 200, 255));
                        }
                        else if (neighbors == 2) {
                            cellText.setFillColor(colors[selectedColor]);
                        }
                        else if (neighbors == 3) {
                            cellText.setFillColor(sf::Color(255, 220, 100));
                        }
                        else {
                            cellText.setFillColor(sf::Color(255, 245, 200));
                        }
                    }
                    else {
                        cellText.setString(".");
                        cellText.setFillColor(sf::Color(65, 65, 65));
                    }

                    sf::FloatRect bounds = cellText.getLocalBounds();

                    cellText.setPosition(sf::Vector2f(
                        j * cellSize + (cellSize - bounds.size.x) / 2
                            - bounds.position.x,
                        i * cellSize + (cellSize - bounds.size.y) / 2
                            - bounds.position.y
                    ));

                    window.draw(cellText);
                }

                // Block display mode
                else {

                    if (game.getCell(i, j) == 1) {
                        cell.setFillColor(colors[selectedColor]);
                    }
                    else {
                        cell.setFillColor(sf::Color(30, 30, 30));
                    }

                    window.draw(cell);
                }
            }
        }

        // Draw the control panel background
        sf::RectangleShape panel(
            sf::Vector2f(panelWidth, height)
        );

        panel.setPosition(sf::Vector2f(boardWidth, 0));
        panel.setFillColor(sf::Color(22, 28, 25));

        window.draw(panel);

        // Control panel title
        sf::Text title(font, "Simulation Controls", 18);
        title.setPosition(sf::Vector2f(buttonX, 15));
        window.draw(title);

        // Start and pause button
        drawButton(window, font,
                   paused ? "Start" : "Pause",
                   buttonX, 50,
                   buttonWidth, buttonHeight);

        // Next generation button
        drawButton(window, font, "Next Generation",
                   buttonX, 90,
                   buttonWidth, buttonHeight);

        // Speed label
        sf::Text speedText(
            font,
            "Speed: " + to_string(speed) + " gen/s",
            16
        );

        speedText.setPosition(sf::Vector2f(buttonX, 135));
        window.draw(speedText);

        // Speed buttons
        drawButton(window, font, "-",
                   buttonX, 165, 80, buttonHeight);

        drawButton(window, font, "+",
                   buttonX + 100, 165, 80, buttonHeight);

        // Pattern section title
        sf::Text patternTitle(font, "Starting Patterns", 18);

        patternTitle.setPosition(
            sf::Vector2f(buttonX, 215)
        );

        window.draw(patternTitle);

        // Draw starting pattern buttons
        for (int i = 0; i < 6; i++) {

            drawButton(window, font,
                       patternNames[i],
                       buttonX,
                       250 + i * 40,
                       buttonWidth - 40,
                       buttonHeight);

            // Draw information button
            drawButton(window, font,
                       "i",
                       buttonX + buttonWidth - 30,
                       250 + i * 40,
                       30,
                       buttonHeight);
        }

        // Appearance section
        sf::Text appearanceTitle(font, "Appearance", 18);

        appearanceTitle.setPosition(
            sf::Vector2f(buttonX, 500)
        );

        window.draw(appearanceTitle);

        // Display mode buttons
        drawButton(window, font,
                asciiMode ? "Blocks" : "Blocks *",
                buttonX, 535, 85, 28);

        drawButton(window, font,
                asciiMode ? "ASCII *" : "ASCII",
                buttonX + 95, 535, 85, 28);

        // Color buttons
        for (int i = 0; i < 5; i++) {

            sf::RectangleShape swatch(
                sf::Vector2f(32, 18)
            );

            swatch.setPosition(
                sf::Vector2f(buttonX + i * 36, 580)
            );

            swatch.setFillColor(colors[i]);

            // Highlight the selected color
            if (selectedColor == i) {
                swatch.setOutlineColor(sf::Color::White);
                swatch.setOutlineThickness(2);
            }

            window.draw(swatch);

            // Color name
            sf::Text colorLabel(font, colorNames[i], 10);

            sf::FloatRect bounds = colorLabel.getLocalBounds();

            colorLabel.setPosition(sf::Vector2f(
                buttonX + i * 36 + (32 - bounds.size.x) / 2
                    - bounds.position.x,
                602
            ));

            window.draw(colorLabel);
        }

        // Clear button
        drawButton(window, font, "Clear Board",
                   buttonX, 645,
                   buttonWidth, buttonHeight);

        // Generation counter
        sf::Text generationText(
            font,
            "Generation: " +
            to_string(game.getGeneration()),
            16
        );

        generationText.setPosition(
            sf::Vector2f(buttonX, 690)
        );

        window.draw(generationText);

        // Population counter
        sf::Text populationText(
            font,
            "Population: " +
            to_string(game.countLivingCells()),
            16
        );

        populationText.setPosition(
            sf::Vector2f(buttonX, 715)
        );

        window.draw(populationText);

        // Draw the information panel if it is open
        if (selectedInfo != -1) {

            drawPatternInfo(window, font,
                            selectedInfo,
                            boardWidth + panelWidth,
                            height);
        }

        window.display();
    }
}