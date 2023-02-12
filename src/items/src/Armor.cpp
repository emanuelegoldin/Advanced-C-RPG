#include "Armor.h"

Armor::Armor(const config::ConfigTable& itemConfig, const ResourceLoader& loader)
    : Item(itemConfig, loader),
      armorProtection(itemConfig.value<uint32_t>({ "armor_protection" })) {}

void Armor::useItem([[maybe_unused]] Player& player, [[maybe_unused]] GameObject& targetEntity) {}

void Armor::useItem([[maybe_unused]] Player& player) {
    player.getInventory().equipItem(equipmentSlot, getItemId());
    player.incrementShieldScore(armorProtection);
    Item::useItem(player);
}

void Armor::unequip(Player& player) {
    player.decrementShieldScore(armorProtection);
}
