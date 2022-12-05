#include "ItemLoader.h"

ItemLoader::ItemLoader(const config::Config &initialValues, const ResourceLoader &loader) {
    (void) initialValues;

    // TODO: load from config file
    itemMap[1] = std::make_unique<Item>(1, loader.getTexture("assets/items/weapons.png", {160, 544, 32, 32}));
    itemMap[2] = std::make_unique<Item>(2, loader.getTexture("assets/items/weapons2.png", {2, 196, 26, 26}));
    itemMap[3] = std::make_unique<Item>(3, loader.getTexture("assets/items/weapons3.png", {64, 1312, 32, 32}));
}

Item& ItemLoader::loadItemFromId(const u_int32_t itemId) {
    if (itemMap.find(itemId) == itemMap.end()){
        throw std::logic_error("Item could not be found");
    }
    std::cout << itemMap.at(itemId).get() << std::endl;
    return *itemMap.at(itemId);
}

ItemLoader::~ItemLoader() = default;
