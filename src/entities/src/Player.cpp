#include <cmath>
#include "Player.h"

#include "ResourcePath.h"

Player::Player()
        : Entity() {
    movementSpeed = 100.f;
    sf::Vector2f hitboxSize(15.f, 21.f);
    sf::Vector2f hitboxOffset(0.f, 0.f);

    nextPosition.left = 0.f;
    nextPosition.top = 0.f;
    nextPosition.width = hitboxSize.x;
    nextPosition.height = hitboxSize.y;

    createHitbox(sprite.getPosition(), hitboxOffset, hitboxSize);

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

sf::Vector2f Player::calculateVelocity(const float &dTime) {
    sf::Vector2f velocity = {0, 0};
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

    // Normalize velocity vector for diagonal movement
    if (velocity.x != 0 && velocity.y != 0) {
        velocity /= std::sqrt(2.f);
    }

    return velocity * dTime * movementSpeed;
}

void Player::move(const float &dTime) {
    lastPosition = sprite.getGlobalBounds();
    sprite.move(calculateVelocity(dTime));
    hitbox->setPosition(sprite.getPosition().x, sprite.getPosition().y);
}
