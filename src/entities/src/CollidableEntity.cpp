#include "CollidableEntity.h"

CollidableEntity::CollidableEntity([[maybe_unused]] const config::Config& initialValues,
                                   [[maybe_unused]] const ResourceLoader& loader,
                                   const SfxService& sfxService)
    : Entity(initialValues, loader, sfxService),
      hp{ initialValues.value<uint32_t>({ "entity", "hp" }) },
      base_attack_value{ initialValues.value<uint32_t>({ "entity", "attack" }) },
      shield_score{ initialValues.value<uint32_t>({ "entity", "shield" }) },
      base_initiative{ initialValues.value<uint32_t>({ "entity", "initiative" }) },
      experience{ initialValues.value<uint32_t>({ "entity", "exp" }) },
      movementSpeed(initialValues.value<float>({ "entity", "movement_speed" })),
      hitbox(getPosition(),
             initialValues.value<sf::Vector2f>({ "collidable_entity", "hitbox_offset" }),
             initialValues.value<sf::Vector2f>({ "collidable_entity", "hitbox_size" })) {}

void CollidableEntity::initHitbox(sf::Vector2f position, sf::Vector2f offset, sf::Vector2f size) {
    hitbox = Hitbox(position, offset, size);
}

void CollidableEntity::renderHitbox(sf::RenderTarget& target) {
    hitbox.render(target);
}

sf::Vector2f CollidableEntity::getPosition() const {
    return hitbox.getPosition();
}

void CollidableEntity::setPosition(float x, float y) {
    setPosition({ x, y });
}

void CollidableEntity::setPosition(sf::Vector2f position) {
    position -= hitbox.getOffset();
    Entity::setPosition(position);
    hitbox.setPosition(position);
}

sf::FloatRect CollidableEntity::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
}


uint32_t CollidableEntity::getHp() const {
    return hp;
}

uint32_t CollidableEntity::getBaseAttackValue() const {
    return base_attack_value;
}

uint32_t CollidableEntity::getShieldScore() const {
    return shield_score;
}

bool CollidableEntity::isAlive() const {
    return hp > 0;
}

void CollidableEntity::setHp(uint32_t new_amount) {
    hp = new_amount;
}

void CollidableEntity::setShieldScore(uint32_t new_amount) {
    shield_score = new_amount;
}

uint32_t CollidableEntity::getInitiative() {
    return base_initiative;
}

uint32_t CollidableEntity::getExperience() const {
    return experience;
}

uint32_t CollidableEntity::receiveDamage(uint32_t damage_value) {
    if (damage_value < getShieldScore()) {
        return 0;
    }

    uint32_t direct_damage = damage_value - getShieldScore();
    hp = (hp >= direct_damage) ? hp - direct_damage : 0;
    return direct_damage;
}

float CollidableEntity::getMovementSpeed() const {
    return movementSpeed;
}

void CollidableEntity::setMovementSpeed(float speed) {
    movementSpeed = speed;
}

void CollidableEntity::loadFrom(const config::ConfigTable &config) {
    Entity::loadFrom(config);
    hp = config.value<decltype(hp)>({ "hp" });
    base_attack_value = config.value<decltype(base_attack_value)>({ "attack" });
    shield_score = config.value<decltype(shield_score)>({ "shield" });
    base_initiative = config.value<decltype(base_initiative)>({ "initiative" });
}

void CollidableEntity::saveTo(config::ConfigTable &target) const {
    Entity::saveTo(target);
    target.set({ "hp" }, hp);
    target.set({ "attack" }, base_attack_value);
    target.set({ "shield" }, shield_score);
    target.set({ "initiative" }, base_initiative);

}
