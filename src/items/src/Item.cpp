#include "Item.h"

Item::Item(u_int32_t itemId) : itemId(itemId) {}

Item::Item(u_int32_t itemId, const sf::Texture& texture) : itemId(itemId), sprite(texture) {}

Item::~Item() = default;
