#include "Item.h"

Item::Item(const sf::FloatRect& bounds, const std::string& name) : bounds(bounds), name(name) {}

const sf::FloatRect& Item::getBounds() const {
    return bounds;
}

const std::string& Item::getName() const {
    return name;
}

void Item::render(sf::RenderTarget& target) const {
    sf::RectangleShape rectangle;
    rectangle.setSize(sf::Vector2f(16.f, 16.f));
    rectangle.setPosition(bounds.left, bounds.top);
    rectangle.setFillColor(sf::Color::Magenta);
    target.draw(rectangle);
}
