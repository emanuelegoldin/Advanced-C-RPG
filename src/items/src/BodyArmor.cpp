#include "BodyArmor.h"

BodyArmor::BodyArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Armor(itemConfig, loader) {
    equipmentSlot = EquipmentSlot::BodyArmorSlot;
}
