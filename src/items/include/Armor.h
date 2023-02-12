#pragma once

#include "EquipmentSlotEnum.h"
#include "Item.h"
#include <cstdint>

class Armor : public Item {
  private:
    uint32_t armorProtection;

  public:
    Armor(const config::ConfigTable& itemConfig, const ResourceLoader& loader);

    void useItem(Player& player, GameObject& targetEntity) override;
    void useItem(Player& player) override;
    virtual void unequip(Player& player) override;
};
