#include "Item.h"

Item::Item(const config::ConfigTable& itemConfig, const ResourceLoader& loader) {
    itemId = itemConfig.value<u_int32_t>({"id"});
    auto texturePath = itemConfig.value<std::string>({ "texture" });
    auto textureArea = itemConfig.value<sf::IntRect>({ "texture_area" });
    texture = loader.getTexture(texturePath, textureArea);
    sprite = sf::Sprite(texture);
}

Item::~Item() = default;
