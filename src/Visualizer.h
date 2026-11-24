#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <SFML/Graphics.hpp>
#include <string>
#include "GameOfLife.h"

class Visualizer {
private:
    int cellSize;
    int panelWidth;
    int speed;
    int infoPanelWidth;

    void drawButton(sf::RenderWindow& window,
                    const sf::Font& font,
                    std::string label,
                    int x, int y,
                    int width, int height);

    bool buttonClicked(int mouseX, int mouseY,
                       int x, int y,
                       int width, int height);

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
    Visualizer(int size);

    void run(GameOfLife& game);
};

#endif