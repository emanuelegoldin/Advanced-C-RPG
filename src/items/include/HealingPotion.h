#pragma once

#include "Item.h"

class HealingPotion : public Item {
  private:
    uint32_t healing;
  public:
    HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader, uint32_t healing);
    ~HealingPotion() override;

    void useItem(Player& player, GameObject& targetEntity) override;
    void useItem(Player& player) override;
};
