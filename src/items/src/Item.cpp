#include "Item.h"

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader) {
    itemId = itemConfig.value<uint32_t>({"id"});
    auto texturePath = itemConfig.value<std::string>({ "texture" });
    auto textureArea = itemConfig.value<sf::IntRect>({ "texture_area" });
    texture = loader.getTexture(texturePath);
    sprite = sf::Sprite(texture);
    sprite.setTextureRect(textureArea);
}

Item::~Item() = default;

uint32_t Item::getItemId() const {
    return itemId;
}

void Item::useItem([[maybe_unused]] Entity& targetEntity) {

}
