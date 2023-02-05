#include "BodyArmor.h"

BodyArmor::BodyArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader,
                     const SfxService& sfxService) : Armor(itemConfig, loader, sfxService) {
    equipmentSlot = EquipmentSlot::BodyArmorSlot;
}
