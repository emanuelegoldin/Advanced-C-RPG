#include "ItemLoader.h"

ItemLoader::ItemLoader(const config::Config &initialValues, const ResourceLoader &loader) {
    (void) initialValues;

    // TODO: load from config file
    // TODO: change constructor of Item - pass config for one item
    // TODO: use dot implementation

    auto itemConfTable = initialValues.table({ "items" });
    for (auto it = itemConfTable->begin(); it != itemConfTable->end(); ++it) {
        if (it.isTable()) {
            auto itemConfValue = it.table().value();
            auto itemId = itemConfValue.value<u_int32_t>({ "id" });
            itemMap[itemId] = std::make_unique<Item>(itemConfValue, loader);
        }
    }

//    itemMap[1] = std::make_unique<Item>(initialValues.value<u_int32_t>({ "item", "id" }), loader.getTexture(
//        initialValues.value<std::string>({ "item", "texture" }),
//        initialValues.value<sf::IntRect>({ "item", "texture_area" })
//        ));
//    itemMap[1] = std::make_unique<Item>(1, loader.getTexture("assets/items/weapons.png", {160, 544, 32, 32}));
//    itemMap[2] = std::make_unique<Item>(2, loader.getTexture("assets/items/weapons2.png", {2, 196, 26, 26}));
//    itemMap[3] = std::make_unique<Item>(3, loader.getTexture("assets/items/weapons3.png", {64, 1312, 32, 32}));
}

Item& ItemLoader::loadItemFromId(const u_int32_t itemId) {
    if (itemMap.find(itemId) == itemMap.end()){
        throw std::logic_error("Item could not be found");
    }
    std::cout << itemMap.at(itemId).get() << std::endl;
    return *itemMap.at(itemId);
}

ItemLoader::~ItemLoader() = default;
