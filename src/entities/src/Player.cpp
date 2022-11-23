#include "Player.h"

Player::Player() : Entity() {
    createHitbox(sprite, 0.f, 0.f, 15.f, 21.f);
}

Player::Player(const config::Config& initialValues, const ResourceLoader& loader)
    : Entity(initialValues, loader) {
    createHitbox(sprite, 0.f, 0.f, 15.f, 21.f);
}

void Player::update(sf::Time dTime) {
    if (this->isIdle()) {
        updateAnimation(dTime, "idle");
    } else {
        updateMovement(dTime);
    }
    hitbox->update();
}

void Player::render(sf::RenderTarget& target) {
    target.draw(sprite);
    if (hitbox) {
        hitbox->render(target);
    }
}

void Player::move(float x, float y, sf::Time dTime) {
    sprite.move(x * movementSpeed * dTime.asSeconds(), y * movementSpeed * dTime.asSeconds());
}

void Player::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Player::updateMovement(sf::Time dTime) {
    if (moveLeft) {
        if (orientationIsRight) {
            sprite.setOrigin({ sprite.getLocalBounds().width, 0 });
            sprite.scale({ -1, 1 });
            orientationIsRight = false;
        }
        move(-1.f, 0.f, dTime);
    }
    if (moveRight) {
        if (!orientationIsRight) {
            sprite.setOrigin({ 0, 0 });
            sprite.scale({ -1, 1 });
            orientationIsRight = true;
        }
        move(1.f, 0.f, dTime);
    }
    if (moveUp) {
        move(0.f, -1.f, dTime);
    }
    if (moveDown) {
        move(0.f, 1.f, dTime);
    }

    updateAnimation(dTime, "move");
}

bool Player::isIdle() {
    return !(this->moveLeft || this->moveUp || this->moveRight || this->moveDown);
}
