#include "ItemObject.h"

ItemObject::ItemObject(const uint32_t itemId, const std::string& itemName, const SfxService& sfxService,
                       const std::optional<std::reference_wrapper<config::ConfigTable>>& animations,
                       sf::Sprite sprite)
                       : GameObject(itemName, sfxService, animations, std::move(sprite)),
                         item_id(itemId),
                         is_picked_up(false) {

}

bool ItemObject::isOnMap() const {
    return !is_picked_up;
}

void ItemObject::setIsPickedUp(bool state) {
    is_picked_up = state;
}

sf::Sprite& ItemObject::getSprite() {
    return sprite;
}

void ItemObject::update([[maybe_unused]] sf::Time dTime) {

}

void ItemObject::render(sf::RenderTarget &target) const {
    if (isOnMap()) {
        target.draw(sprite);
    }
}

void ItemObject::move([[maybe_unused]] sf::Time dTime) {

}

void ItemObject::saveTo(config::ConfigTable &target) const {
    target.set({ "is_picked_up" }, is_picked_up);
    GameObject::saveTo(target);
}

void ItemObject::loadFrom(const config::ConfigTable &config) {
    setIsPickedUp(config.value<int>({ "is_picked_up" }));
    GameObject::loadFrom(config);
}

ItemObject::~ItemObject() = default;
