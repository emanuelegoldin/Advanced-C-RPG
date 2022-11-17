#ifndef DIALOGBOX_H
#define DIALOGBOX_H

#include <string>

#include <SFML/Graphics.hpp>

class DialogBox {
  private:
    sf::Text text;
    sf::RectangleShape background;

  public:
    DialogBox(const std::string& text, sf::Vector2f size, sf::Vector2f position,
              const sf::Font& font);
    ~DialogBox();
    void render(sf::RenderTarget& target);
};

#endif