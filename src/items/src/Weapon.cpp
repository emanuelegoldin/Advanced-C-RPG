#include "../include/Weapon.h"

Weapon::Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader)
    : Item(itemConfig, loader), damage_(itemConfig.value<uint32_t>({ "damage" })) {}

void Weapon::useItem(Player& player) {
    player.getInventory().equipItem(EquipmentSlot::WeaponSlot, getItemId());
    player.incrementBaseAttackValue(damage_);
    Item::useItem(player);
}

uint32_t Weapon::getDamage() {
    return damage_;
}

void Weapon::unequipped(Player& player) {
    player.decrementBaseAttackValue(damage_);
}