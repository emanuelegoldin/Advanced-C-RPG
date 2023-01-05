#ifndef ITEM_H
#define ITEM_H

#include <SFML/Graphics.hpp>

class Item {
  private:
    sf::RectangleShape shape;
    std::string name;

  public:
    Item(const sf::FloatRect& bounds, const std::string& name);

    [[nodiscard]] const std::string& getName() const;
    sf::FloatRect getGlobalBounds() const;

    void setColor(const sf::Color& color);
    void render(sf::RenderTarget& target) const;
};

#endif
