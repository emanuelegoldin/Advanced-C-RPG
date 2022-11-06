#ifndef DIALOGBOX_H
#define DIALOGBOX_H

#include "Font.h"

class DialogBox{
    private:
        sf::Text text;
        sf::RectangleShape background;
        std::vector<std::string> chuncks;
        Font font;
    public:
        DialogBox(std::string text, sf::Vector2f size, sf::Vector2f position, const Font& font);
        ~DialogBox();
        void render(sf::RenderTarget& target);
};

#endif