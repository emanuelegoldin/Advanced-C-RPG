#include "ItemLoader.h"

ItemLoader::ItemLoader(const config::Config &initialValues, const ResourceLoader &loader) {
    const std::vector<config::ConfigTable> items = initialValues.arrayOfTables({ "items" });

    for (const auto& table : items) {
        auto item = std::make_unique<Item>(table, loader);
        itemMap[item->getItemId()] = std::move(item);
    }
}

Item& ItemLoader::loadItemFromId(const uint32_t itemId) {
    if (itemMap.find(itemId) == itemMap.end()){
        throw std::logic_error("Item could not be found");
    }
    return *itemMap.at(itemId);
}

ItemLoader::~ItemLoader() = default;
