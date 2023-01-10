#ifndef INVENTORY_H
#define INVENTORY_H

#include "Entity.h"

class Inventory {
private:
    // Key: Item ID; Value: Quantity
    std::unordered_map<uint32_t, uint32_t> items;
    static inline u_int8_t max_stack_size = 99;

    static uint32_t calcNewItemStackSizeAdd(uint32_t currentSize, uint32_t quantityToAdd);
    static uint32_t calcNewItemStackSizeSubtract(uint32_t currentSize, uint32_t quantityToSubtract);

public:
    Inventory();
    ~Inventory();

    uint32_t addItemsToInventory(uint32_t itemId, uint32_t quantity);
    uint32_t removeItemsFromInventory(uint32_t itemId, uint32_t quantity);
    bool canUseItem(uint32_t itemId) const;
    std::unordered_map<uint32_t, uint32_t> getAllItems() const;
    uint32_t getItemQuantity(uint32_t itemId) const;
};


#endif //INVENTORY_H
