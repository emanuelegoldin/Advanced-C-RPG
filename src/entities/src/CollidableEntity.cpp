#include "CollidableEntity.h"

CollidableEntity::CollidableEntity([[maybe_unused]] const config::Config& initialValues,
                                   [[maybe_unused]] const ResourceLoader& loader,
                                   const SfxService& sfxService)
    : Entity(initialValues, loader, sfxService),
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

void CollidableEntity::saveTo(config::ConfigTable &target) const {
    Entity::saveTo(target);
}

void CollidableEntity::loadFrom(const config::ConfigTable &config) {
    Entity::loadFrom(config);
}
