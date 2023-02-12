#include "GameObject.h"
#include <fmt/core.h>
#include <iostream>
#include <utility>

GameObject::GameObject(const config::Config& initialValues, const ResourceLoader& loader,
                       const SfxService& sfxService)
    : GameObject(initialValues.value<std::string>({"game_object", "name" }), sfxService,
                 initialValues.table({ "animation" }),
                 loader.getTexture(initialValues.value<std::string>({ "game_object", "texture" }),
                               initialValues.value<sf::IntRect>({ "game_object", "texture_area" }))) {}

GameObject::GameObject(const config::ConfigTable& initialValuesTable, const ResourceLoader& loader,
                       const SfxService& sfxService)
    : GameObject(initialValuesTable.value<std::string>({"game_object", "name" }), sfxService,
                 initialValuesTable.table({ "animation" }),
                 loader.getTexture(initialValuesTable.value<std::string>({ "game_object", "texture" })),
                 initialValuesTable.value<sf::IntRect>({ "game_object", "texture_area" })) {}

GameObject::GameObject(std::string name, const SfxService& sfxService,
                       const std::optional<const config::ConfigTable>& animations,
                       const sf::Texture& texture, sf::IntRect textureRect)
    : name(std::move(name)), sprite(texture, textureRect), sfxService(sfxService) {
    loadAnimations(animations);
}

GameObject::GameObject(std::string name, const SfxService& sfxService,
                       const std::optional<const config::ConfigTable>& animations, sf::Sprite entitySprite)
    : name(std::move(name)), sprite(std::move(entitySprite)), sfxService(sfxService) {
    loadAnimations(animations);
}

sf::Vector2f GameObject::getPosition() const {
    return sprite.getPosition();
}

void GameObject::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void GameObject::setPosition(sf::Vector2f position) {
    sprite.setPosition(position);
}

void GameObject::setLastPosition(float x, float y) {
    lastPosition = { x, y, sprite.getGlobalBounds().width, sprite.getGlobalBounds().height };
}

void GameObject::setLastPosition(sf::Vector2f position) {
    sf::Vector2f size = { sprite.getGlobalBounds().width, sprite.getGlobalBounds().height };
    lastPosition = { position, size };
}

sf::FloatRect GameObject::getGlobalBounds() const {
    return sprite.getGlobalBounds();
}

sf::Vector2i GameObject::getGridPosition(int gridSize) const {
    return { static_cast<int>((sprite.getPosition().x + sprite.getLocalBounds().width / 2) /
                              static_cast<float>(gridSize)),
             static_cast<int>((sprite.getPosition().y + sprite.getLocalBounds().height / 2) /
                              static_cast<float>(gridSize)) };
}

const sf::FloatRect& GameObject::getLastPosition() const {
    return lastPosition;
}

const sf::Sprite& GameObject::getSprite() const {
    return sprite;
}

float GameObject::rotation() const {
    return sprite.getRotation();
}

void GameObject::scaleSprite(sf::Vector2f scale) {
    sprite.scale(scale);
}

AnimationResult GameObject::updateAnimation(sf::Time dTime, const std::string& animation) {
    if (animations.contains(animation)) {
        return animations.at(animation).update(dTime);
    }
    throw std::logic_error(
        fmt::format("Animation {}s does not exist for entity {}.", animation, getName()));
}

void GameObject::loadAnimations(const std::optional<const config::ConfigTable>& animation_config) {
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

void GameObject::playSfx(const std::string& sfxName) {
    const auto& bufferOpt = sfxService.getSfxBuffer(sfxName);
    if (bufferOpt.has_value()) {
        sfx.setBuffer(bufferOpt.value());
        sfx.play();
    } else {
        std::cerr << "could not find sfx " << sfxName << std::endl;
    }
}

const std::string& GameObject::getName() const {
    return name;
}

void GameObject::disableAnimation() {
    animate_ = false;
}

void GameObject::enableAnimation() {
    animate_ = true;
}

bool GameObject::isAnimationActive() const {
    return animate_;
}

int GameObject::getSpecifier() const {
    return specifier;
}

void GameObject::setSpecifier(int specifierId) {
    specifier = specifierId;
}

int GameObject::getGlobalMapId() const {
    return global_map_id;
}

void GameObject::setGlobalMapId(int globalMapId) {
    global_map_id = globalMapId;
}

bool GameObject::isOnMap() const {
    return true;
}

void GameObject::saveTo(config::ConfigTable& target) const {
    target.set({ "position" }, getPosition());

    sf::IntRect texture_rect{ sprite.getTextureRect() };
    target.set({ "texture_rect" }, std::move(texture_rect));

    target.set({ "specifier" }, getSpecifier());
    target.set({ "global_map_id" }, getGlobalMapId());
}

void GameObject::loadFrom(const config::ConfigTable& config) {
    enableAnimation();
    setPosition(config.value<sf::Vector2f>({ "position" }));
    setSpecifier(config.value<int>({ "specifier" }));
    setGlobalMapId(config.value<int>({ "global_map_id" }));
    sprite.setTextureRect(config.value<sf::IntRect>({ "texture_rect" }));
}

void GameObject::setQuestId(uint32_t questId) {
    quest_id_ = questId;
}

uint32_t GameObject::getQuestId() {
    return quest_id_;
}