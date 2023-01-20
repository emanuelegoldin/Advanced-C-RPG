#include "../include/Weapon.h"

Weapon::Weapon(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Item(itemConfig, loader) {

}

void Weapon::useItem(Player &player) {
    player.getInventory().equipItem(EquipmentSlot::WeaponSlot, getItemId());
    Item::useItem(player);
}