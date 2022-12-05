#ifndef INVENTORY_H
#define INVENTORY_H

#include "Entity.h"

class Inventory {
private:
    // Key: Item ID; Value: Quantity
    std::unordered_map<u_int32_t, u_int32_t> items;
    static inline u_int8_t max_stack_size = 99;

    static u_int32_t calcNewItemStackSizeAdd(u_int32_t currentSize, u_int32_t quantityToAdd);
    static u_int32_t calcNewItemStackSizeSubtract(u_int32_t currentSize, u_int32_t quantityToSubtract);

public:
    Inventory();
    ~Inventory();

    u_int32_t addItemsToInventory(u_int32_t itemId, u_int32_t quantity);
    u_int32_t removeItemsFromInventory(u_int32_t itemId, u_int32_t quantity);
};


#endif //INVENTORY_H
