#include "LegArmor.h"

LegArmor::LegArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Armor(itemConfig, loader) {
    equipableToSlot = EquipmentSlot::LegArmorSlot;
}
