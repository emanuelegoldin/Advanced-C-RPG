#include "Player.h"

#include <cmath>

#include <fmt/core.h>

Player::Player() : CollidableEntity() {}

Player::Player(const config::Config& initialValues, const ResourceLoader& loader)
    : CollidableEntity(initialValues, loader) {}

void Player::update(sf::Time dTime) {
    if (isMoving()) {
        move(dTime);
    } else if (isAttacking()) {
        bool finished = updateAnimationOnce(dTime, attack_animation_);
        if (finished)
            animation_ = Player::Animation::Idle;
    } else {
        updateAnimation(dTime, idle_animation_);
    }
}

void Player::render(sf::RenderTarget& target) const {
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
    updateAnimation(dTime, move_animation_);
}

CombatResult Player::performCombatAction(Entity& target, std::optional<uint32_t> damage_modifier) {
    auto [initiative, action] = getCombatAction();
    switch (action) {
        case CombatAction::None: {
            uint32_t direct_damage = target.receiveDamage(100);
            return { .action_name = "lazing around",
                     .action_result =
                         fmt::format("Daringly you start to power-nap in front of the "
                                     "{}....\n....zzz.....\nNothing beats "
                                     "a good rest you inflict {} damage.",
                                     target.getName(), direct_damage, target.getName()) };
        }
        case CombatAction::Fight: {
            uint32_t attack_damage = getBaseAttackValue();
            uint32_t direct_damage = target.receiveDamage(attack_damage);
            setAttack();
            direct_damage += damage_modifier.value_or(0);
            return { .action_name = "basic attack",
                     .action_result =
                         fmt::format("You swing your imaginary sword and inflict {} damage.",
                                     direct_damage, target.getName(), target.getHp()) };
        }
        default: {
            return { .action_name = "run",
                     .action_result =
                         fmt::format("You run away from the imposing {}.", target.getName()) };
        }
    }
}

void Player::setIdle() {
    moveDown = moveUp = moveLeft = moveRight = false;
    animation_ = Player::Animation::Idle;
}

void Player::setAttack() {
    animation_ = Player::Animation::Attack;
}

void Player::setCombatAction(CombatAction action) {
    combat_action_ = action;
}

std::pair<uint32_t, Player::CombatAction> Player::getCombatAction() const {
    uint32_t initiative = (combat_action_ == CombatAction::None)  ? 1
                          : (combat_action_ == CombatAction::Run) ? 99
                                                                  : 50;
    return std::make_pair(initiative, combat_action_);
}

bool Player::isIdle() const {
    return animation_ == Player::Animation::Idle;
}

bool Player::isAttacking() const {
    return animation_ == Player::Animation::Attack;
}

bool Player::isMoving() const {
    return moveDown || moveLeft || moveRight || moveUp;
}

Inventory& Player::getInventory() {
    return this->inventory;
}
