#ifndef SELECTION_H
#define SELECTION_H

#include <SFML/Graphics.hpp>
#include "Font.h"
#include "SelectionItem.h"

class Selection{
    private:
        std::vector<SelectionItem> items = {};
        std::vector<sf::Text> labels = {};
        sf::RectangleShape background, cursor;
        int curSelection = 0;
        sf::Vector2f origin;

    public:
        Selection(std::vector<SelectionItem> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font);
        ~Selection();
        void update();
        void render(sf::RenderTarget& target);
        void onSelect();
        void moveCursorLeft();
        void moveCursorRight();
};

#endif