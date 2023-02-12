#include "Item.h"

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader)
    : itemId(itemConfig.value<uint32_t>({ "id" })),
      name(itemConfig.value<std::string>({ "name" })),
      description(itemConfig.value<std::string>({ "description" })),
      effectDescription(itemConfig.value<std::string>({ "effect_description" })),
      texture(loader.getTexture(itemConfig.value<std::string>({ "texture" }))),
      textureArea(itemConfig.value<sf::IntRect>({ "texture_area" })),
      sprite(sf::Sprite(texture, textureArea)),
      equipmentSlot(EquipmentSlot::None) {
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

void Item::useItem(Player& player, [[maybe_unused]] GameObject& targetEntity) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::useItem(Player& player) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::unequip([[maybe_unused]] Player& player){};

EquipmentSlot Item::getEquipmentSlot() const {
    return equipmentSlot;
}

bool Item::isEquipable() const {
    return equipmentSlot != EquipmentSlot::None;
}

const std::string &Item::getItemName() const {
    return name;
}
