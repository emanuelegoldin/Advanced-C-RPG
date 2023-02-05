#include "Item.h"

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader,
           const SfxService& sfxService)
    : Entity(itemConfig, loader, sfxService),
      itemId(itemConfig.value<uint32_t>({ "id" })),
      description(itemConfig.value<std::string>({ "description" })),
      effectDescription(itemConfig.value<std::string>({ "effect_description" })),
//      texture(loader.getTexture(itemConfig.value<std::string>({ "entity", "texture" }))),
//      textureArea(itemConfig.value<sf::IntRect>({ "entity", "texture_area" })),
      equipmentSlot(EquipmentSlot::None) {
//    sprite.setTexture(texture);
//    sprite.setTextureRect(textureArea);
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

void Item::saveTo(config::ConfigTable& target) const {
    sf::Vector2f position = sprite.getPosition();
    target.set({ "id" }, itemId);
    target.set({ "position" }, std::move(position));
}

void Item::useItem(Player& player, [[maybe_unused]] Entity& targetEntity) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::useItem(Player& player) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::loadFrom(const config::ConfigTable& config) {
    auto id = config.value<uint32_t>({ "id" });

    if (itemId != id) {
        throw std::invalid_argument(fmt::format(
            "Invalid load: Tried to load item with id {} using save data from id {}.", itemId, id));
    }

    sprite.setPosition(config.value<sf::Vector2f>({ "position" }));
}

void Item::unequip([[maybe_unused]] Player& player){};

EquipmentSlot Item::getEquipmentSlot() const {
    return equipmentSlot;
}

bool Item::isEquipable() const {
    return equipmentSlot != EquipmentSlot::None;
}

void Item::update([[maybe_unused]] sf::Time dTime) {

}

void Item::render([[maybe_unused]] sf::RenderTarget& target) const {

}

void Item::move([[maybe_unused]] sf::Time dTime) {

}
