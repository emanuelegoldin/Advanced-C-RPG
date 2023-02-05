#pragma once

#include "BodyArmor.h"
#include "HeadArmor.h"
#include "HealingPotion.h"
#include "Item.h"
#include "LegArmor.h"
#include "ResourceLoader.h"
#include "Weapon.h"

class ItemLoader {
  private:
    std::unordered_map<uint32_t, std::unique_ptr<Item>> itemMap;

  public:
    ItemLoader(const config::Config& initialValues, const ResourceLoader& loader, const SfxService& sfxService);
    ~ItemLoader();

    Item& loadItemFromId(uint32_t itemId) const;
};
