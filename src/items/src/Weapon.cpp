#include "../include/Weapon.h"

Weapon::Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader, uint32_t damage)
    : Item(itemConfig, loader), damage(damage) {}

void Weapon::useItem(Player& player) {
    player.getInventory().equipItem(EquipmentSlot::WeaponSlot, getItemId());
    player.incrementBaseAttackValue(damage);
    Item::useItem(player);
}

uint32_t Weapon::getDamage() {
    return damage;
}

void Weapon::unequipped(Player& player) {
    player.decrementBaseAttackValue(damage_);
}