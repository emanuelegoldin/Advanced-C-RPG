#ifndef SELECTION_H
#define SELECTION_H

#include <SFML/Graphics.hpp>
#include "Font.h"

class Selection{
    private:
        sf::RectangleShape background, cursor;
        int curSelection = 0;
        sf::Vector2f origin;
        std::vector<sf::Text> items = {};

    public:
        Selection(std::vector<std::string> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font);
        ~Selection();
        void update();
        void render(sf::RenderTarget& target);
        void moveCursorLeft();
        void moveCursorRight();
};

#endif