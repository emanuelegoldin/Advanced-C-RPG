#include <cmath>
#include "Player.h"

#include "ResourcePath.h"

Player::Player()
        : Entity() {
    movementSpeed = 100.f;
    float width = 15.f;
    float height = 21.f;

    nextPosition.left = 0.f;
    nextPosition.top = 0.f;
    nextPosition.width = width;
    nextPosition.height = height;

    createHitbox(sprite.getPosition().x, sprite.getPosition().y, 0.f, 0.f, width, height);

    const ResourcePath asset_path("assets/characters/player.png");
    if (texture.loadFromFile(asset_path.path().string(), sf::IntRect(17, 22, 15, 21))) {
        sprite.setTexture(texture);
    }
}

void Player::update([[maybe_unused]]const float &dTime) {
    move(dTime);
}

void Player::render(sf::RenderTarget &target) {
    target.draw(sprite);
}

void Player::renderHitbox(sf::RenderTarget &target) {
    if (hitbox) {
        hitbox->render(target);
    }
}

void Player::move([[maybe_unused]]const float &dTime) {
    sprite.move(velocity);
    hitbox->setPosition(sprite.getPosition().x, sprite.getPosition().y);
}

const sf::FloatRect &Player::getNextPositionBounds() {
    nextPosition.left = getPosition().x + velocity.x;
    nextPosition.top = getPosition().y + velocity.y;
    return nextPosition;
}

void Player::updateVelocity(const float &dTime) {
    velocity = {0, 0};
    if (moveLeft) {
        if (orientationIsRight) {
            sprite.setOrigin({sprite.getLocalBounds().width, 0});
            sprite.scale({-1, 1});
            orientationIsRight = false;
        }
        velocity.x -= 1;
    }
    if (moveRight) {
        if (!orientationIsRight) {
            sprite.setOrigin({0, 0});
            sprite.scale({-1, 1});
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

    if (velocity.x != 0 && velocity.y != 0) {
        velocity /= std::sqrt(2.f);
    }
    velocity *= dTime * movementSpeed;
}
