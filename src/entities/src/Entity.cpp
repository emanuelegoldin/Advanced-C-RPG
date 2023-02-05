#include "Entity.h"
#include <fmt/core.h>
#include <iostream>

Entity::Entity(const config::Config& initialValues, const ResourceLoader& loader,
               const SfxService& sfxService)
    : movementSpeed(initialValues.value<float>({ "entity", "movement_speed" })),
      sprite(loader.getTexture(initialValues.value<std::string>({ "entity", "texture" }),
                               initialValues.value<sf::IntRect>({ "entity", "texture_area" }))),
      sfxService(sfxService), name{ initialValues.value<std::string>({ "entity", "name" }) },
      hp{ initialValues.value<uint32_t>({ "entity", "hp" }) },
      base_attack_value{ initialValues.value<uint32_t>({ "entity", "attack" }) },
      shield_score{ initialValues.value<uint32_t>({ "entity", "shield" }) },
      base_initiative{ initialValues.value<uint32_t>({ "entity", "initiative" }) }, experience{
          initialValues.value<uint32_t>({ "entity", "exp" })
      } {
    loadAnimations(initialValues.table({ "animation" }));
}

sf::Vector2f Entity::getPosition() const {
    return sprite.getPosition();
}

void Entity::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Entity::setPosition(sf::Vector2f position) {
    sprite.setPosition(position);
}

void Entity::setLastPosition(float x, float y) {
    lastPosition = { x, y, sprite.getGlobalBounds().width, sprite.getGlobalBounds().height };
}

void Entity::setLastPosition(sf::Vector2f position) {
    sf::Vector2f size = { sprite.getGlobalBounds().width, sprite.getGlobalBounds().height };
    lastPosition = { position, size };
}

sf::FloatRect Entity::getGlobalBounds() const {
    return sprite.getGlobalBounds();
}

sf::Vector2i Entity::getGridPosition(int gridSize) const {
    return { static_cast<int>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) /
                              static_cast<float>(gridSize)),
             static_cast<int>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) /
                              static_cast<float>(gridSize)) };
}

const sf::FloatRect& Entity::getLastPosition() const {
    return lastPosition;
}

float Entity::getMovementSpeed() const {
    return movementSpeed;
}

void Entity::setMovementSpeed(float speed) {
    movementSpeed = speed;
}

const sf::Sprite& Entity::getSprite() const {
    return sprite;
}

float Entity::rotation() const {
    return sprite.getRotation();
}

void Entity::scaleSprite(sf::Vector2f scale) {
    sprite.scale(scale);
}

AnimationResult Entity::updateAnimation(sf::Time dTime, const std::string& animation) {
    if (animations.contains(animation)) {
        return animations.at(animation).update(dTime);
    }
    throw std::logic_error(
        fmt::format("Animation {}s does not exist for entity {}.", animation, getName()));
}

void Entity::loadAnimations(const std::optional<const config::ConfigTable>& animation_config) {
    if (animation_config.has_value()) {
        const config::ConfigTable& t = animation_config.value();
        for (auto it = t.begin(); it != t.end(); ++it) {
            if (it.isTable()) {
                std::string animation_name{ it.key() };
                animations.insert({ animation_name, Animation(sprite, it.table().value()) });
            }
        }
    }
}

void Entity::playSfx(const std::string& sfxName) {
    const auto& bufferOpt = sfxService.getSfxBuffer(sfxName);
    if (bufferOpt.has_value()) {
        sfx.setBuffer(bufferOpt.value());
        sfx.play();
    } else {
        std::cerr << "could not find sfx " << sfxName << std::endl;
    }
}

const std::string& Entity::getName() const {
    return name;
}

uint32_t Entity::getHp() const {
    return hp;
}

uint32_t Entity::getBaseAttackValue() const {
    return base_attack_value;
}

uint32_t Entity::getShieldScore() const {
    return shield_score;
}

bool Entity::isAlive() const {
    return hp > 0;
}

void Entity::setHp(uint32_t new_amount) {
    hp = new_amount;
}

void Entity::setShieldScore(uint32_t new_amount) {
    shield_score = new_amount;
}

uint32_t Entity::getInitiative() {
    return base_initiative;
}

uint32_t Entity::getExperience() const {
    return experience;
}

uint32_t Entity::receiveDamage(uint32_t damage_value) {
    if (damage_value < getShieldScore()) {
        return 0;
    }

    uint32_t direct_damage = damage_value - getShieldScore();
    hp = (hp >= direct_damage) ? hp - direct_damage : 0;
    return direct_damage;
}

void Entity::saveTo(config::ConfigTable& target) const {
    target.set({ "hp" }, hp);
    target.set({ "attack" }, base_attack_value);
    target.set({ "shield" }, shield_score);
    target.set({ "initiative" }, base_initiative);
    target.set({ "position" }, getPosition());

    sf::IntRect texture_rect{ sprite.getTextureRect() };
    target.set({ "texture_rect" }, std::move(texture_rect));
}

void Entity::loadFrom(const config::ConfigTable& config) {
    enableAnimation();
    hp = config.value<decltype(hp)>({ "hp" });
    base_attack_value = config.value<decltype(base_attack_value)>({ "attack" });
    shield_score = config.value<decltype(shield_score)>({ "shield" });
    base_initiative = config.value<decltype(base_initiative)>({ "initiative" });
    setPosition(config.value<sf::Vector2f>({ "position" }));
    sprite.setTextureRect(config.value<sf::IntRect>({ "texture_rect" }));
}

void Entity::disableAnimation() {
    animate_ = false;
}

void Entity::enableAnimation() {
    animate_ = true;
}

bool Entity::isAnimationActive() const {
    return animate_;
}
