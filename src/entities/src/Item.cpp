#include "Item.h"

Item::Item(const sf::FloatRect& bounds, const std::string& name) : name(name) {
    shape.setSize(sf::Vector2f(16.f, 16.f));
    shape.setPosition(bounds.left, bounds.top);
    shape.setFillColor(sf::Color::Magenta);
}

sf::FloatRect Item::getGlobalBounds() const {
    return { shape.getPosition(), shape.getSize() };
}

const std::string& Item::getName() const {
    return name;
}

void Item::setColor(const sf::Color& color) {
    shape.setFillColor(color);
}

void Item::render(sf::RenderTarget& target) const {
    target.draw(shape);
}
