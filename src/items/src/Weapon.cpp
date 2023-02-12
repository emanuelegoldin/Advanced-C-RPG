#include "Weapon.h"

Weapon::Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader, uint32_t damage)
    : Item(itemConfig, loader),
      damage(damage) {
    equipmentSlot = EquipmentSlot::WeaponSlot;
}

void Weapon::useItem([[maybe_unused]] Player& player, [[maybe_unused]] GameObject& targetEntity) {}

void Weapon::useItem(Player& player) {
    player.getInventory().equipItem(EquipmentSlot::WeaponSlot, getItemId());
    player.incrementBaseAttackValue(damage);
    Item::useItem(player);
}

uint32_t Weapon::getDamage() {
    return damage;
}

void Weapon::unequip(Player& player) {
    player.decrementBaseAttackValue(damage);
}