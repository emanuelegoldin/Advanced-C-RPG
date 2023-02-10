#include "Item.h"

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader,
           const SfxService& sfxService)
    : Entity(itemConfig, loader, sfxService),
      itemId(itemConfig.value<uint32_t>({ "id" })),
      description(itemConfig.value<std::string>({ "description" })),
      effectDescription(itemConfig.value<std::string>({ "effect_description" })),
      equipmentSlot(EquipmentSlot::None) {
    entity_type = EntityType::EntityItem;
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
    target.set({ "specifier" }, itemId);
    Entity::saveTo(target);
}

void Item::useItem(Player& player, [[maybe_unused]] Entity& targetEntity) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::useItem(Player& player) {
    player.getInventory().removeItemsFromInventory(getItemId(), 1);
}

void Item::loadFrom(const config::ConfigTable& config) {
    Entity::loadFrom(config);
    auto id = config.value<uint32_t>({ "specifier" });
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
    target.draw(sprite);
}

void Item::move([[maybe_unused]] sf::Time dTime) {

}
