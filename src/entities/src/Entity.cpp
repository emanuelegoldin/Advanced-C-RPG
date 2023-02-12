#include "Entity.h"

Entity::Entity([[maybe_unused]] const config::Config& initialValues,
               [[maybe_unused]] const ResourceLoader& loader,
               const SfxService& sfxService)
    : GameObject(initialValues, loader, sfxService),
      hp{ initialValues.value<uint32_t>({ "entity", "hp" }) },
      base_attack_value{ initialValues.value<uint32_t>({ "entity", "attack" }) },
      shield_score{ initialValues.value<uint32_t>({ "entity", "shield" }) },
      base_initiative{ initialValues.value<uint32_t>({ "entity", "initiative" }) },
      experience{ initialValues.value<uint32_t>({ "entity", "exp" }) },
      movementSpeed(initialValues.value<float>({ "entity", "movement_speed" })),
      hitbox(getPosition(),
             initialValues.value<sf::Vector2f>({ "collidable_entity", "hitbox_offset" }),
             initialValues.value<sf::Vector2f>({ "collidable_entity", "hitbox_size" })) {}

void Entity::initHitbox(sf::Vector2f position, sf::Vector2f offset, sf::Vector2f size) {
    hitbox = Hitbox(position, offset, size);
}

void Entity::renderHitbox(sf::RenderTarget& target) {
    hitbox.render(target);
}

sf::Vector2f Entity::getPosition() const {
    return hitbox.getPosition();
}

void Entity::setPosition(float x, float y) {
    setPosition({ x, y });
}

void Entity::setPosition(sf::Vector2f position) {
    position -= hitbox.getOffset();
    GameObject::setPosition(position);
    hitbox.setPosition(position);
}

sf::FloatRect Entity::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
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

float Entity::getMovementSpeed() const {
    return movementSpeed;
}

void Entity::setMovementSpeed(float speed) {
    movementSpeed = speed;
}

void Entity::loadFrom(const config::ConfigTable &config) {
    GameObject::loadFrom(config);
    hp = config.value<decltype(hp)>({ "hp" });
    base_attack_value = config.value<decltype(base_attack_value)>({ "attack" });
    shield_score = config.value<decltype(shield_score)>({ "shield" });
    base_initiative = config.value<decltype(base_initiative)>({ "initiative" });
}

void Entity::saveTo(config::ConfigTable &target) const {
    GameObject::saveTo(target);
    target.set({ "hp" }, hp);
    target.set({ "attack" }, base_attack_value);
    target.set({ "shield" }, shield_score);
    target.set({ "initiative" }, base_initiative);

}
