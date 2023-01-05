#ifndef ITEM_H
#define ITEM_H

#include <SFML/Graphics.hpp>

class Item {
  private:
    sf::FloatRect bounds;
    std::string name;

  public:
    Item(const sf::FloatRect& bounds, const std::string& name);

    [[nodiscard]] const sf::FloatRect& getBounds() const;
    [[nodiscard]] const std::string& getName() const;

    void render(sf::RenderTarget& target) const;
};

#endif
