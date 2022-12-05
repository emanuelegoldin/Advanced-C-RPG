#include "Inventory.h"

Inventory::Inventory() = default;
Inventory::~Inventory() = default;

u_int32_t Inventory::addItemsToInventory(const u_int32_t itemId, const u_int32_t quantity) {
    u_int32_t newItemStackSize;
    if (items.find(itemId) == items.end()) {
        newItemStackSize = calcNewItemStackSizeAdd(0, quantity);
    }
    else {
        newItemStackSize = items[itemId] = calcNewItemStackSizeAdd(items[itemId], quantity);
    }
    items[itemId] = newItemStackSize;
    return newItemStackSize;
}

u_int32_t Inventory::removeItemsFromInventory(const u_int32_t itemId, const u_int32_t quantity) {
    if (items.find(itemId) == items.end()) {
        return 0;
    }
    else {
        return items[itemId] = calcNewItemStackSizeSubtract(items[itemId], quantity);
    }
}

u_int32_t Inventory::calcNewItemStackSizeAdd(const u_int32_t currentSize, const u_int32_t quantityToAdd) {
    if (currentSize >= max_stack_size || currentSize + quantityToAdd >= max_stack_size) {
        return max_stack_size;
    }
    else {
        return currentSize + quantityToAdd;
    }
}

u_int32_t Inventory::calcNewItemStackSizeSubtract(const u_int32_t currentSize, const u_int32_t quantityToSubtract) {
    if (currentSize <= 0 || quantityToSubtract >= currentSize) {
        return 0;
    }
    else {
        return currentSize - quantityToSubtract;
    }
}
