#include "Hitbox.h"

Hitbox::Hitbox(sf::Sprite &sprite, float offsetX, float offsetY, float width, float height)
        : sprite(sprite), offsetX(offsetX), offsetY(offsetY) {
    this->hitbox.setPosition(sprite.getPosition().x + offsetX,
                             sprite.getPosition().y + offsetY);
    this->hitbox.setSize(sf::Vector2f(width, height));
    this->hitbox.setFillColor(sf::Color::Transparent);
    this->hitbox.setOutlineThickness(1.f);
    this->hitbox.setOutlineColor(sf::Color::Red);
}

Hitbox::~Hitbox() {

}

void Hitbox::update() {
    this->hitbox.setPosition(this->sprite.getPosition().x + this->offsetX,
                             this->sprite.getPosition().y + this->offsetY);
}

void Hitbox::render(sf::RenderTarget &target) {
    target.draw(this->hitbox);
}

bool Hitbox::checkIntersect(const sf::FloatRect& rectF) {
    return this->hitbox.getGlobalBounds().intersects(rectF);
}
