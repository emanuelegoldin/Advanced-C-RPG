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
        : Entity() {
    movementSpeed = 100.f;

    createHitbox(sprite, 0.f, 0.f, 15.f, 21.f);
    const ResourcePath asset_path("assets/characters/player.png");
    if (texture.loadFromFile(asset_path.path().string(), sf::IntRect(16,21,260,140))) {
        sprite.setTexture(texture);
    }
    this->sprite.setTextureRect(sf::IntRect(0,0,15,21));
    this->initAnimations();
}

void Player::update(const sf::Time &dTime) {
    if (this->isIdle())
        this->animations.at("IDLE").update(dTime);
    else
        updateMovement(dTime);
    hitbox->update();
}

void Player::render(sf::RenderTarget &target) {
    target.draw(sprite);
    if (hitbox) {
        hitbox->render(target);
    }
}

void Player::move(float x, float y, const sf::Time &dTime) {
    sprite.move(x * movementSpeed * dTime.asSeconds(), y * movementSpeed * dTime.asSeconds());
}

void Player::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Player::updateMovement(const sf::Time &dTime) {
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
    this->animations.at("MOVE").update(dTime);
}

bool Player::isIdle(){
    return !(this->moveLeft || this->moveUp || this->moveRight || this->moveDown);
}
