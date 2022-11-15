#include "Player.h"

#include "ResourcePath.h"

Player::Player()
        : Entity() {
    movementSpeed = 100.f;

    createHitbox(sprite.getPosition().x, sprite.getPosition().y, 0.f, 0.f, 15.f, 21.f);

    const ResourcePath asset_path("assets/characters/player.png");
    if (texture.loadFromFile(asset_path.path().string(), sf::IntRect(17, 22, 15, 21))) {
        sprite.setTexture(texture);
    }
}

void Player::update(const float &dTime) {
    updateMovement(dTime);
    hitbox->setPosition(sprite.getPosition().x, sprite.getPosition().y);
}

void Player::render(sf::RenderTarget &target) {
    target.draw(sprite);
    if (hitbox) {
        hitbox->render(target);
    }
}

void Player::move(const float &x, const float &y, const float &dTime) {
    sprite.move(x * movementSpeed * dTime, y * movementSpeed * dTime);
}

void Player::setPosition(const float &x, const float &y) {
    sprite.setPosition(x, y);
}

void Player::updateMovement(const float &dTime) {
    if (moveLeft) {
        if (orientationIsRight) {
            sprite.setOrigin({sprite.getLocalBounds().width, 0});
            sprite.scale({-1, 1});
            orientationIsRight = false;
        }
        move(-1.f, 0.f, dTime);
    }
    if (moveRight) {
        if (!orientationIsRight) {
            sprite.setOrigin({0, 0});
            sprite.scale({-1, 1});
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
}
