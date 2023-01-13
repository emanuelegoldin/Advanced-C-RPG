#include "BodyArmor.h"

BodyArmor::BodyArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Armor(itemConfig, loader) {
    equipableToSlot = EquipmentSlot::BodyArmorSlot;
}
