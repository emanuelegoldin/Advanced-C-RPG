#include "Player.h"
#include "SfxService.h"

#include <cmath>

#include <fmt/core.h>

Player::Player(const config::Config& initialValues, const ResourceLoader& loader,
               const SfxService& sfxService)
    : CollidableEntity(initialValues, loader, sfxService),
      current_hp_(hp), level_{ initialValues.value<uint32_t>({ "entity", "level" }) },
      experience_until_next_level_{ initialValues.value<uint32_t>(
          { "entity", "exp_until_next_lvl" }) } {}

void Player::update(sf::Time dTime) {
    if (animate_) {
        if (!isAlive()) {
            auto [animation_finished, sound] = updateAnimationOnce(dTime, death_animation_);
            if (animation_finished)
                disableAnimation();
        } else if (isMoving()) {
            move(dTime);
        } else if (isAttacking()) {
            auto [animation_finished, sound] = updateAnimationOnce(dTime, attack_animation_);
            if (animation_finished)
                animation_ = Player::Animation::Idle;
        } else {
            updateAnimation(dTime, idle_animation_);
        }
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
    if (updateAnimation(dTime, move_animation_).reproduceSound) {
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
            setAttack();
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
    animation_ = Player::AnimationType::Idle;
}

void Player::setAttack() {
    animation_ = Player::AnimationType::Attack;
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
    return animation_ == Player::AnimationType::Idle;
}

bool Player::isAttacking() const {
    return animation_ == Player::AnimationType::Attack;
}

bool Player::isMoving() const {
    return moveDown || moveLeft || moveRight || moveUp;
}

Inventory& Player::getInventory() {
    return this->inventory;
}

void Player::saveTo(config::ConfigTable& table) const {
    Entity::saveTo(table);
    table.set({ "orientation_right" }, orientationIsRight);
    table.set({ "experience" }, experience);
    table.set({ "exp_until_next_lvl" }, experience_until_next_level_);
    table.set({ "level" }, level_);
    table.set({ "current_hp" }, current_hp_);
    inventory.saveTo(table);
}

void Player::loadFrom(const config::ConfigTable& table) {
    enableAnimation();
    setIdle();
    Entity::loadFrom(table);
    inventory.loadFrom(table);

    orientationIsRight = table.value<bool>({ "orientation_right" });

    // set sprite to a "neutral" state
    updateAnimation(sf::microseconds(0), "idle");
    sprite.setScale({ 1, 1 });

    // rotate sprite to match the orientation
    if (!orientationIsRight) {
        sprite.setOrigin({ sprite.getLocalBounds().width, 0 });
        sprite.scale({ -1, 1 });
    } else {
        sprite.setOrigin({ 0, 0 });
    }

    level_ = table.value<uint32_t>({ "level" });
    experience = table.value<uint32_t>({ "experience" });
    experience_until_next_level_ = table.value<uint32_t>({ "exp_until_next_lvl" });
    current_hp_ = table.value<uint32_t>({ "current_hp" });
}

void Player::incrementHp(uint32_t increment) {
    hp += increment;
}

void Player::decrementHp(uint32_t decrement) {
    hp = decrement < hp ? hp - decrement : 0;
}

void Player::incrementShieldScore(uint32_t increment) {
    shield_score += increment;
}

void Player::decrementShieldScore(uint32_t decrement) {
    shield_score = decrement < shield_score ? shield_score - decrement : 0;
}

void Player::incrementBaseAttackValue(uint32_t increment) {
    base_attack_value += increment;
}

void Player::decrementBaseAttackValue(uint32_t decrement) {
    base_attack_value = decrement < base_attack_value ? base_attack_value - decrement : 0;
}

void Player::heal(uint32_t healing_factor) {
    current_hp_ = std::min(current_hp_ + healing_factor, hp);
}

bool Player::canHeal() const {
    return current_hp_ < hp;
}

uint32_t Player::receiveDamage(uint32_t damage_value) {
    if (damage_value < getShieldScore()) {
        return 0;
    }
    uint32_t direct_damage = damage_value - getShieldScore();
    current_hp_ = (current_hp_ >= direct_damage) ? current_hp_ - direct_damage : 0;
    return direct_damage;
}

bool Player::isAlive() const {
    return current_hp_ > 0;
}

uint32_t Player::getCurrentHp() const {
    return current_hp_;
}

void Player::gainExpPoints(uint32_t exp_points) {
    experience += exp_points;
    if (experience >= experience_until_next_level_)
        levelUp();
};

void Player::levelUp() {
    level_++;

    // If you gain exactly the experience you need to level up --> experience = 0
    // If you gain more experience --> experience = experience - experience_until_next_level
    experience =
        experience_until_next_level_ < experience ? experience - experience_until_next_level_ : 0;

    experience_until_next_level_ = std::floor(std::pow(2, 1 + level_ / 3));

    incrementHp(level_up_hp_increment);
    base_initiative--;

    // Heal when leveling up
    current_hp_ = hp;
}

uint32_t Player::getLevel() const {
    return level_;
}

uint32_t Player::getExpUntilNextLevel() const {
    return experience_until_next_level_;
}