#include "Hitbox.h"

Hitbox::Hitbox(const sf::Vector2f& position, const sf::Vector2f& offset, const sf::Vector2f& size)
    : offset(offset) {
    hitbox.setPosition(position.x + offset.x, position.y + offset.y);
    hitbox.setSize(size);
    hitbox.setFillColor(sf::Color::Transparent);
    hitbox.setOutlineThickness(-1.f);
    hitbox.setOutlineColor(sf::Color::Red);
}

bool Hitbox::intersects(const sf::FloatRect& rectF) {
    return hitbox.getGlobalBounds().intersects(rectF);
}

const sf::Vector2f& Hitbox::getPosition() const {
    return hitbox.getPosition();
}

sf::FloatRect Hitbox::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
}

sf::Vector2f Hitbox::getOffset() const {
    return offset;
}

void Hitbox::setPosition(const float& x, const float& y) {
    hitbox.setPosition(x + offset.x, y + offset.y);
}

void Hitbox::setPosition(const sf::Vector2f& position) {
    hitbox.setPosition(position + offset);
}

void Hitbox::render(sf::RenderTarget& target) {
    target.draw(hitbox);
}
