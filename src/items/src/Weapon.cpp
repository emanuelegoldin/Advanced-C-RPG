#include "../include/Weapon.h"

Weapon::Weapon(const config::ConfigTable &itemConfig, const ResourceLoader &loader, uint32_t damage) : Item(itemConfig, loader), damage(damage) {

}

void Weapon::useItem(Player &player) {
    player.getInventory().equipItem(EquipmentSlot::WeaponSlot, getItemId());
    Item::useItem(player);
}