#include <cmath>
#include "Player.h"

#include "ResourcePath.h"

void Player::initAnimations(){
    Animation move{this->sprite};
    move.addFrames(6, 1, sf::seconds(.15f),sf::Vector2i{3,1});
    this->animations.insert({"MOVE", move});

    Animation idle{this->sprite};
    idle.addFrames(6, 0, sf::seconds(.15f),sf::Vector2i{3,1});
    this->animations.insert({"IDLE", idle});
}

Player::Player()
        : CollidableEntity() {
    movementSpeed = 100.f;
    sf::Vector2f hitboxSize(15.f, 21.f);
    sf::Vector2f hitboxOffset(0.f, 0.f);

    nextPosition.left = 0.f;
    nextPosition.top = 0.f;
    nextPosition.width = hitboxSize.x;
    nextPosition.height = hitboxSize.y;

    initHitbox(sprite.getPosition(), hitboxOffset, hitboxSize);

    const ResourcePath asset_path("assets/characters/player.png");
    if (texture.loadFromFile(asset_path.path().string(), sf::IntRect(16,21,260,140))) {
        sprite.setTexture(texture);
    }
    sprite.setTextureRect(sf::IntRect(0,0,15,21));
    initAnimations();
}

void Player::update(sf::Time dTime) {
    if (isIdle()) {
        animations.at("IDLE").update(dTime);
    } else {
        move(dTime);
    }
}

void Player::render(sf::RenderTarget &target) {
    target.draw(sprite);
}

void Player::renderHitbox(sf::RenderTarget &target) {
    hitbox.render(target);
}

sf::Vector2f Player::calculateVelocity(sf::Time dTime) {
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

    return velocity * dTime.asSeconds() * movementSpeed;
}

void Player::move(sf::Time dTime) {
    lastPosition = sprite.getGlobalBounds();
    sprite.move(calculateVelocity(dTime));
    hitbox.setPosition(sprite.getPosition().x, sprite.getPosition().y);
    this->animations.at("MOVE").update(dTime);
}

bool Player::isIdle(){
    return !(this->moveLeft || this->moveUp || this->moveRight || this->moveDown);
}
