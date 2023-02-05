#include "ItemLoader.h"

ItemLoader::ItemLoader(const config::Config& initialValues, const ResourceLoader& loader,
                       const SfxService& sfxService) {
    const std::vector<config::ConfigTable> items = initialValues.arrayOfTables({ "items" });

    for (const auto& table : items) {
        auto itemTypeStr = table.value<std::string>({ "type" });
        if (itemTypeStr == "HEALING_POTION") {
            auto healingPower = table.value<uint32_t>({ "healing_power" });
            auto item = std::make_unique<HealingPotion>(table, loader, sfxService, healingPower);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "STAMINA_POTION") {
            // TODO: replace with StaminaPotion class
            auto item = std::make_unique<Item>(table, loader, sfxService);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "MANA_POTION") {
            // TODO: replace with ManaPotion class
            auto item = std::make_unique<Item>(table, loader, sfxService);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "WEAPON") {
            auto damage = table.value<uint32_t>({ "damage" });
            auto item = std::make_unique<Weapon>(table, loader, sfxService, damage);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "HEAD_ARMOR") {
            auto item = std::make_unique<HeadArmor>(table, loader, sfxService);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "BODY_ARMOR") {
            auto item = std::make_unique<BodyArmor>(table, loader, sfxService);
            itemMap[item->getItemId()] = std::move(item);
        } else if (itemTypeStr == "LEG_ARMOR") {
            auto item = std::make_unique<LegArmor>(table, loader, sfxService);
            itemMap[item->getItemId()] = std::move(item);
        } else {
            throw std::logic_error("Item type is undefined");
        }
    }
}

Item& ItemLoader::loadItemFromId(const uint32_t itemId) const {
    if (itemMap.find(itemId) == itemMap.end()) {
        throw std::logic_error("Item could not be found");
    }
    return *itemMap.at(itemId);
}

ItemLoader::~ItemLoader() = default;
