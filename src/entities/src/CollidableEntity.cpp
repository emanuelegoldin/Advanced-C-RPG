#include "CollidableEntity.h"

CollidableEntity::CollidableEntity() {
    hitbox = Hitbox();
}

void CollidableEntity::initHitbox(const sf::Vector2f &position, const sf::Vector2f &offset, const sf::Vector2f &size) {
    hitbox = Hitbox(position, offset, size);
}

const sf::Vector2f &CollidableEntity::getPosition() const {
    return hitbox.getPosition();
}

void CollidableEntity::setPosition(const float &x, const float &y) {
    sprite.setPosition(x, y);
    hitbox.setPosition(sprite.getPosition().x, sprite.getPosition().y);
}

void CollidableEntity::setPosition(const sf::Vector2f &position) {
    sprite.setPosition(position);
    hitbox.setPosition(position);
}

sf::FloatRect CollidableEntity::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
}
