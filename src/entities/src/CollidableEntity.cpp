#include "CollidableEntity.h"

//CollidableEntity::CollidableEntity() {
//    hitbox = Hitbox();
//}

CollidableEntity::CollidableEntity([[maybe_unused]] const config::Config& initialValues,
                                   [[maybe_unused]] const ResourceLoader& loader,
                                   SfxService& sfxService)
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
    Entity::setPosition(x, y);
    hitbox.setPosition(sprite.getPosition().x, sprite.getPosition().y);
}

void CollidableEntity::setPosition(sf::Vector2f position) {
    Entity::setPosition(position);
    hitbox.setPosition(position);
}

sf::FloatRect CollidableEntity::getGlobalBounds() const {
    return hitbox.getGlobalBounds();
}
