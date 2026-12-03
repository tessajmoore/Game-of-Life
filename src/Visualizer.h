#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <SFML/Graphics.hpp>
#include <string>
#include "GameOfLife.h"

class Visualizer {
private:
    // Display settings and simulation speed
    int cellSize;
    int panelWidth;
    int speed;
    int infoPanelWidth;

    // Draw a button
    void drawButton(sf::RenderWindow& window,
                    const sf::Font& font,
                    std::string label,
                    int x, int y,
                    int width, int height);

    // Check if a button was clicked
    bool buttonClicked(int mouseX, int mouseY,
                       int x, int y,
                       int width, int height);

    // Load a starting pattern
    void loadPattern(GameOfLife& game, int pattern);

    // Display pattern information in the side panel
    void drawPatternInfo(sf::RenderWindow& window,
                         const sf::Font& font,
                         int pattern,
                         int x,
                         int height);

    // Resize the window when the information panel opens or closes
    void resizeWindow(sf::RenderWindow& window,
                      int width, int height);

public:
    // Constructor
    Visualizer(int size);

    // Run the simulation
    void run(GameOfLife& game);
};

#endif