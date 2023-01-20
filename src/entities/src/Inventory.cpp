#include "Inventory.h"
#include <iostream>

Inventory::Inventory() {
    addItemsToInventory(1, 1);
    addItemsToInventory(2, 1);
    addItemsToInventory(3, 1);
    addItemsToInventory(4, 102);
    addItemsToInventory(5, 2);
    addItemsToInventory(6, 3);
    addItemsToInventory(7, 1);
    addItemsToInventory(8, 1);
    addItemsToInventory(9, 1);
    addItemsToInventory(10, 1);
    addItemsToInventory(11, 1);
    addItemsToInventory(12, 1);
};

uint32_t Inventory::addItemsToInventory(const uint32_t itemId, const uint32_t quantity) {
    uint32_t newItemStackSize;
    if (items.find(itemId) == items.end()) {
        newItemStackSize = calcNewItemStackSizeAdd(0, quantity);
    } else {
        newItemStackSize = items[itemId] = calcNewItemStackSizeAdd(items[itemId], quantity);
    }
    items[itemId] = newItemStackSize;
    return newItemStackSize;
}

uint32_t Inventory::removeItemsFromInventory(const uint32_t itemId, const uint32_t quantity) {
    if (items.find(itemId) == items.end()) {
        return 0;
    } else {
        auto newStackSize = calcNewItemStackSizeSubtract(items[itemId], quantity);
        if (newStackSize == 0) {
            items.erase(itemId);
        } else {
            items[itemId] = newStackSize;
        }
        return newStackSize;
    }
}

uint32_t Inventory::calcNewItemStackSizeAdd(const uint32_t currentSize,
                                            const uint32_t quantityToAdd) {
    return std::clamp((currentSize + quantityToAdd), static_cast<uint32_t>(0), max_stack_size);
}

uint32_t Inventory::calcNewItemStackSizeSubtract(const uint32_t currentSize,
                                                 const uint32_t quantityToSubtract) {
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
    } else {
        return items.at(itemId);
    }
}

uint32_t Inventory::equipItem(const EquipmentSlot equipmentSlot, const uint32_t itemId) {
    if (canUseItem(itemId)) {
        // Swap items if slot is already occupied
        if (equipment[equipmentSlot] != 0) {
            addItemsToInventory(equipment[equipmentSlot], 1);
        }
        equipment[equipmentSlot] = itemId;
        return itemId;
    } else {
        throw std::logic_error("Armor piece is not in player's inventory");
    }
}

uint32_t Inventory::unequipItem(uint32_t itemId) {
    for (auto equipmentItem : equipment) {
        if (equipmentItem.second == itemId) {
            equipment[equipmentItem.first] = 0;
            addItemsToInventory(itemId, 1);
            return itemId;
        }
    }
    return 0;
}

const std::unordered_map<EquipmentSlot, uint32_t>& Inventory::getEquippedItems() const {
    return equipment;
}

bool Inventory::weaponIsEquipped() {
    return equipment[EquipmentSlot::WeaponSlot] != 0;
}

bool Inventory::bodyArmorIsEquipped() {
    return equipment[EquipmentSlot::BodyArmorSlot] != 0;
}