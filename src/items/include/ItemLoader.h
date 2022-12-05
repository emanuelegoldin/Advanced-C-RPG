#ifndef ITEMLOADER_H
#define ITEMLOADER_H


#include "ResourceLoader.h"
#include "Item.h"

class ItemLoader {
private:
    std::unordered_map<u_int32_t, std::unique_ptr<Item>> itemMap;
public:
    ItemLoader(const config::Config& initialValues, const ResourceLoader& loader);
    ~ItemLoader();

    Item& loadItemFromId(u_int32_t itemId);
};


#endif //ITEMLOADER_H
