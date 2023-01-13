#ifndef ITEMLOADER_H
#define ITEMLOADER_H


#include "ResourceLoader.h"
#include "HealingPotion.h"
#include "Weapon.h"
#include "Item.h"
#include "LegArmor.h"
#include "HeadArmor.h"
#include "BodyArmor.h"

class ItemLoader {
private:
    std::unordered_map<uint32_t, std::unique_ptr<Item>> itemMap;
public:
    ItemLoader(const config::Config& initialValues, const ResourceLoader& loader);
    ~ItemLoader();

    Item& loadItemFromId(uint32_t itemId) const;
};


#endif //ITEMLOADER_H
