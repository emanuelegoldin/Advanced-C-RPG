#include "HeadArmor.h"

HeadArmor::HeadArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader,
                     const SfxService& sfxService) : Armor(itemConfig, loader, sfxService) {
    equipmentSlot = EquipmentSlot::HeadArmorSlot;
}
