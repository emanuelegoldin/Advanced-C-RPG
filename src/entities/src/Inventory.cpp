#include "Inventory.h"

Inventory::Inventory() {
    addItemsToInventory(1, 1);
    addItemsToInventory(2, 1);
    addItemsToInventory(3, 1);
    addItemsToInventory(4, 102);
    addItemsToInventory(5, 2);
    addItemsToInventory(6, 3);
};

uint32_t Inventory::addItemsToInventory(const uint32_t itemId, const uint32_t quantity) {
    uint32_t newItemStackSize;
    if (items.find(itemId) == items.end()) {
        newItemStackSize = calcNewItemStackSizeAdd(0, quantity);
    }
    else {
        newItemStackSize = items[itemId] = calcNewItemStackSizeAdd(items[itemId], quantity);
    }
    items[itemId] = newItemStackSize;
    return newItemStackSize;
}

uint32_t Inventory::removeItemsFromInventory(const uint32_t itemId, const uint32_t quantity) {
    if (items.find(itemId) == items.end()) {
        return 0;
    }
    else {
        auto newStackSize = calcNewItemStackSizeSubtract(items[itemId], quantity);
        if (newStackSize == 0) {
            items.erase(itemId);
        }
        else {
            items[itemId] = newStackSize;
        }
        return newStackSize;
    }
}

uint32_t Inventory::calcNewItemStackSizeAdd(const uint32_t currentSize, const uint32_t quantityToAdd) {
    return std::clamp((currentSize + quantityToAdd), static_cast<uint32_t>(0), max_stack_size);
}

uint32_t Inventory::calcNewItemStackSizeSubtract(const uint32_t currentSize, const uint32_t quantityToSubtract) {
    return std::clamp((currentSize - quantityToSubtract), static_cast<uint32_t>(0), max_stack_size);
}

const std::unordered_map<uint32_t, uint32_t>& Inventory::getAllItems() const {
    return items;
}

bool Inventory::canUseItem(uint32_t itemId) const {
    return getItemQuantity(itemId) > 0;
}

uint32_t Inventory::getItemQuantity(uint32_t itemId) const {
    if (items.find(itemId) == items.end()) {
        return 0;
    }
    else {
        return items.at(itemId);
    }
}
