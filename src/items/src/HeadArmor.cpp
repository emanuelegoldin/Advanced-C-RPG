#include "HeadArmor.h"

HeadArmor::HeadArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Armor(itemConfig, loader) {
    equipmentSlot = EquipmentSlot::HeadArmorSlot;
}
