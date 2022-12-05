#include "Player.h"
#include <cmath>

Player::Player() : CollidableEntity() {}

Player::Player(const config::Config& initialValues, const ResourceLoader& loader)
    : CollidableEntity(initialValues, loader) {

    // TODO: move inventory init to game state
    std::cout << inventory.addItemsToInventory(1, 5) << std::endl;
    std::cout << inventory.addItemsToInventory(3, 100) << std::endl;
}

void Player::update(sf::Time dTime) {
    if (this->isIdle()) {
        updateAnimation(dTime, "idle");
    } else {
        move(dTime);
    }
}

void Player::render(sf::RenderTarget& target) {
    target.draw(sprite);
}

sf::Vector2f Player::calculateVelocity(sf::Time dTime) {
    sf::Vector2f velocity = { 0, 0 };
    if (moveLeft) {
        if (orientationIsRight) {
            sprite.setOrigin({ sprite.getLocalBounds().width, 0 });
            sprite.scale({ -1, 1 });
            orientationIsRight = false;
        }
        velocity.x -= 1;
    }
    if (moveRight) {
        if (!orientationIsRight) {
            sprite.setOrigin({ 0, 0 });
            sprite.scale({ -1, 1 });
            orientationIsRight = true;
        }
        velocity.x += 1;
    }
    if (moveUp) {
        velocity.y -= 1;
    }
    if (moveDown) {
        velocity.y += 1;
    }

    // Normalize velocity vector for diagonal movement
    if (velocity.x != 0 && velocity.y != 0) {
        velocity /= std::sqrt(2.f);
    }

    return velocity * dTime.asSeconds() * movementSpeed;
}

void Player::move(sf::Time dTime) {
    lastPosition = sprite.getGlobalBounds();
    CollidableEntity::setPosition(CollidableEntity::getPosition() + calculateVelocity(dTime));
    updateAnimation(dTime, "move");
}

bool Player::isIdle() const {
    return !(moveLeft || moveUp || moveRight || moveDown);
}
