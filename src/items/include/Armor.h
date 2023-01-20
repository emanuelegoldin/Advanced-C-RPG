#pragma once


#include <cstdint>
#include "Item.h"
#include "EquipmentSlotEnum.h"

class Armor : public Item {
private:
    uint32_t armorProtection;
public:
    Armor(const config::ConfigTable &itemConfig, const ResourceLoader &loader);

    void useItem(Player& player) override;
};
