#pragma once

#include "Item.h"

class HealingPotion : public Item {
  private:
  public:
    HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader);
    ~HealingPotion() override;

    void useItem(Entity& entity) override;
};
