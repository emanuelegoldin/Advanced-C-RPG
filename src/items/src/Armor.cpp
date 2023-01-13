#include "../include/Armor.h"

Armor::Armor(const config::ConfigTable &itemConfig, const ResourceLoader &loader)
    : Item(itemConfig, loader), armorProtection(itemConfig.value<uint32_t>({ "armor_protection" })) {
}

void Armor::useItem([[maybe_unused]] Player& player) {
    player.getInventory().equipItem(equipableToSlot, getItemId());
    for (auto item : player.getInventory().getEquippedItems()) {
        std::cout << int(item.first) << std::endl;
        std::cout << item.second << std::endl;
    }
    Item::useItem(player);
}
