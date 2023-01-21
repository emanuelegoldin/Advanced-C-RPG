#include "Item.h"

#include <fmt/core.h>

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader)
    : itemId(itemConfig.value<uint32_t>({ "id" })),
      description(itemConfig.value<std::string>({ "description" })),
      effectDescription(itemConfig.value<std::string>({ "effect_description" })),
      texture(loader.getTexture(itemConfig.value<std::string>({ "texture" }))),
      textureArea(itemConfig.value<sf::IntRect>({ "texture_area" })), sprite(sf::Sprite(texture)),
      equipmentSlot(EquipmentSlot::None) {
    sprite.setTextureRect(textureArea);
}

Item::~Item() = default;

sf::Sprite& Item::getSprite() {
    return sprite;
}

uint32_t Item::getItemId() const {
    return itemId;
}

const std::string& Item::getItemDescription() const {
    return description;
}

const std::string& Item::getItemEffectDescription() const {
    return effectDescription;
}

void Item::useItem([[maybe_unused]] Player& player, [[maybe_unused]] Entity& targetEntity) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::saveTo(config::ConfigTable& target) const {
    sf::Vector2f position = sprite.getPosition();
    target.set({ "id" }, itemId);
    target.set({ "position" }, std::move(position));
}

void Item::loadFrom(const config::ConfigTable& config) {
    uint32_t id = config.value<uint32_t>({ "id" });

    if (itemId != id) {
        throw std::invalid_argument(fmt::format(
            "Inavlid load: Tried to load item with id {} using save data from id {}.", itemId, id));
    }

    sprite.setPosition(config.value<sf::Vector2f>({ "position" }));
}

void Item::useItem([[maybe_unused]] Player& player) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::unequipped([[maybe_unused]] Player& player){};