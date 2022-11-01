#ifndef SELECTION_H
#define SELECTION_H

#include <SFML/Graphics.hpp>
#include "Font.h"

class Selection{
    private:
        sf::RectangleShape background;
        int curSelection = 0;
        sf::Vector2i cursorPos;
        std::vector<sf::Text> items;

    public:
        Selection(std::vector<std::string> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font);
        ~Selection();
        void update(sf::Vector2f translation, int selectionAdjustment);
        void render(sf::RenderTarget& target);
};

#endif