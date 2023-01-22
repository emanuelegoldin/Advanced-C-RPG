#include "Player.h"
#include "SfxService.h"

#include <cmath>

#include <fmt/core.h>

Player::Player(const config::Config& initialValues, const ResourceLoader& loader,
               const SfxService& sfxService)
    : CollidableEntity(initialValues, loader, sfxService) {}

void Player::update(sf::Time dTime) {
    if (this->isIdle()) {
        updateAnimation(dTime, "idle");
    } else {
        move(dTime);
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
    if (updateAnimation(dTime, "move")) {
        int animationNumber = rand() % 3 + 1;
        std::string stepType = "human_step_stone";
        if (isInZone1) {
            stepType = "human_step_grass";
        }
        const auto& soundBuffer =
            sfxService.getSfxBuffer(stepType + "_" + std::to_string(animationNumber));
        if (soundBuffer.has_value()) {
            sfx.setBuffer(soundBuffer->get());
            sfx.play();
        }
    }
}

CombatResult Player::performCombatAction(Entity& target) {
    auto [initiative, action] = getCombatAction();
    switch (action) {
        case CombatAction::None: {
            uint32_t direct_damage = target.receiveDamage(100);
            playSfx("sword_miss_1");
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
            playSfx("sword_hit_2");
            return { .action_name = "basic attack",
                     .action_result =
                         fmt::format("You swing your imaginary sword and inflict {} damage.",
                                     direct_damage, target.getName(), target.getHp()) };
        }
        default: {
            playSfx("human_dash_2");
            return { .action_name = "run",
                     .action_result =
                         fmt::format("You run away from the imposing {}.", target.getName()) };
        }
    }
}

void Player::setIdle() {
    moveDown = moveUp = moveLeft = moveRight = false;
}

void Player::setIsInZone1(bool newValue) {
    isInZone1 = newValue;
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
    return !(moveLeft || moveUp || moveRight || moveDown);
}

Inventory& Player::getInventory() {
    return this->inventory;
}

void Player::saveTo(config::ConfigTable& table) const {
    Entity::saveTo(table);
    table.set({ "orientation_right" }, orientationIsRight);
    inventory.saveTo(table);
}

void Player::loadFrom(const config::ConfigTable& table) {
    Entity::loadFrom(table);
    inventory.loadFrom(table);

    orientationIsRight = table.value<bool>({ "orientation_right" });
    sprite.setScale({ 1, 1 });
    if (!orientationIsRight) {
        sprite.setOrigin({ sprite.getLocalBounds().width, 0 });
        sprite.scale({ -1, 1 });
    } else {
        sprite.setOrigin({ 0, 0 });
    }
}
