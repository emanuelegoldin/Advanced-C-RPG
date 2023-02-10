#include "Entity.h"
#include <fmt/core.h>
#include <iostream>
#include <utility>

Entity::Entity(const config::Config& initialValues, const ResourceLoader& loader,
               const SfxService& sfxService)
        : Entity(
                initialValues.value<std::string>({ "entity", "name" }),
                sfxService,
                initialValues.table({ "animation" }),
                loader.getTexture(initialValues.value<std::string>({ "entity", "texture" }),
                                  initialValues.value<sf::IntRect>({ "entity", "texture_area" })
                                  )) {
}

Entity::Entity(const config::ConfigTable& initialValuesTable, const ResourceLoader& loader,
               const SfxService& sfxService)
        : Entity(
                initialValuesTable.value<std::string>({ "entity", "name" }),
                sfxService,
                initialValuesTable.table({ "entity", "animation" }),
                loader.getTexture(initialValuesTable.value<std::string>({ "entity", "texture" })),
                initialValuesTable.value<sf::IntRect>({ "entity", "texture_area" })) {
}

Entity::Entity(std::string name, const SfxService& sfxService,
               const std::optional<const config::ConfigTable>& animations,
               const sf::Texture& texture, sf::IntRect textureRect)
        :   name( std::move( name ) ),
            sprite( texture, textureRect ),
            sfxService( sfxService ) {
    loadAnimations(animations);
}

Entity::Entity(std::string name, const SfxService& sfxService,
               const std::optional<const config::ConfigTable>& animations,
               sf::Sprite entitySprite)
        :   name(std::move(name)),
            sprite(std::move(entitySprite)),
            sfxService( sfxService ) {
    loadAnimations(animations);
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
<<<<<<< src/entities/src/Entity.cpp
                std::string anim_name{ it.key() };
                animations.insert({ anim_name, Animation(sprite, it.table().value()) });
=======
                std::string animation_name{ it.key() };
                animations.insert({ animation_name, Animation(sprite, it.table().value()) });
>>>>>>> src/entities/src/Entity.cpp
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

void Entity::disableAnimation() {
    animate_ = false;
}

void Entity::enableAnimation() {
    animate_ = true;
}

bool Entity::isAnimationActive() const {
    return animate_;
}

int Entity::getSpecifier() const {
    return specifier;
}

void Entity::setSpecifier(int specifierId) {
    specifier = specifierId;
}

int Entity::getGlobalMapId() const {
    return global_map_id;
}

void Entity::setGlobalMapId(int globalMapId) {
    global_map_id = globalMapId;
}

bool Entity::isOnMap() const {
    return true;
}

void Entity::saveTo(config::ConfigTable& target) const {
    target.set({ "position" }, getPosition());

    sf::IntRect texture_rect{ sprite.getTextureRect() };
    target.set({ "texture_rect" }, std::move(texture_rect));

    target.set({ "specifier" }, getSpecifier());
    target.set({ "global_map_id" }, getGlobalMapId());
}

void Entity::loadFrom(const config::ConfigTable& config) {
    enableAnimation();
    setPosition(config.value<sf::Vector2f>({ "position" }));
    setSpecifier(config.value<int>({ "specifier" }));
    setGlobalMapId(config.value<int>({"global_map_id"}));
    sprite.setTextureRect(config.value<sf::IntRect>({ "texture_rect" }));
}

void Entity::setQuestId(uint32_t questId) {
    quest_id_ = questId;
}

uint32_t Entity::getQuestId() {
    return quest_id_;
}