#include "LegArmor.h"

LegArmor::LegArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader,
                   const SfxService& sfxService) : Armor(itemConfig, loader, sfxService) {
    equipmentSlot = EquipmentSlot::LegArmorSlot;
}
