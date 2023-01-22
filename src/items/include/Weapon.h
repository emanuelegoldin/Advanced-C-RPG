#pragma once

#include "Item.h"

class Weapon : public Item {
  private:
    uint32_t damage;

  public:
    Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader, uint32_t damage);

    void useItem(Player& player) override;
    uint32_t getDamage();
    virtual void unequipped(Player& player) override;
};