#include "Hitbox.h"

Hitbox::Hitbox(const float &x, const float &y, float offsetX, float offsetY, float width, float height)
        : offsetX(offsetX), offsetY(offsetY) {
    hitbox.setPosition(x + offsetX, y + offsetY);
    hitbox.setSize(sf::Vector2f(width, height));
    hitbox.setFillColor(sf::Color::Transparent);
    hitbox.setOutlineThickness(-1.f);
    hitbox.setOutlineColor(sf::Color::Red);
}

bool Hitbox::intersects(const sf::FloatRect &rectF) {
    return hitbox.getGlobalBounds().intersects(rectF);
}

const sf::Vector2f &Hitbox::getPosition() const {
    return hitbox.getPosition();
}

sf::FloatRect Hitbox::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
}

void Hitbox::setPosition(const float &x, const float &y) {
    hitbox.setPosition(x + offsetX, y + offsetY);
}

void Hitbox::render(sf::RenderTarget &target) {
    target.draw(hitbox);
}
