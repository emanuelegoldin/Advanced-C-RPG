#include "Hitbox.h"

Hitbox::Hitbox(sf::Sprite &sprite, float offsetX, float offsetY, float width, float height)
        : sprite(sprite), offsetX(offsetX), offsetY(offsetY) {
    hitbox.setPosition(sprite.getPosition().x + offsetX,
                       sprite.getPosition().y + offsetY);
    hitbox.setSize(sf::Vector2f(width, height));
    hitbox.setFillColor(sf::Color::Transparent);
    hitbox.setOutlineThickness(1.f);
    hitbox.setOutlineColor(sf::Color::Red);
}

void Hitbox::update() {
    hitbox.setPosition(sprite.getPosition().x + offsetX,
                       sprite.getPosition().y + offsetY);
}

void Hitbox::render(sf::RenderTarget &target) {
    target.draw(hitbox);
}

bool Hitbox::checkIntersect(const sf::FloatRect &rectF) {
    return hitbox.getGlobalBounds().intersects(rectF);
}
