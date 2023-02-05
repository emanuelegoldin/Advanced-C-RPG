#include "Inventory.h"
#include <iostream>

Inventory::Inventory() {
//    addItemsToInventory(1, 1);
    addItemsToInventory(2, 1);
//    addItemsToInventory(3, 1);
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
        return no_item;
    } else {
        return items.at(itemId);
    }
}

uint32_t Inventory::equipItem(const EquipmentSlot equipmentSlot, const uint32_t itemId) {
    if (canUseItem(itemId)) {
        // Swap items if slot is already occupied
        if (equipment[equipmentSlot] != no_item) {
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
            equipment[equipmentItem.first] = no_item;
            addItemsToInventory(itemId, 1);
            return itemId;
        }
    }
    return no_item;
}

const std::unordered_map<EquipmentSlot, uint32_t>& Inventory::getEquippedItems() const {
    return equipment;
}

template <typename K, typename V>
void saveTable(config::ConfigTable& config, std::string table_name, std::string key_name,
               std::string value_name, const std::unordered_map<K, V>& to_store) {
    auto table = config.createTable({ table_name });

    std::vector<V> keys;
    std::vector<V> values;

    for (auto [key, value] : to_store) {
        keys.emplace_back(static_cast<V>(key));
        values.emplace_back(value);
    }

    table.setArray({ key_name }, keys.begin(), keys.end());
    table.setArray({ value_name }, values.begin(), values.end());
}

void Inventory::saveTo(config::ConfigTable& config) const {
    saveTable<uint32_t, uint32_t>(config, "inventory", "item_ids", "quantities", items);
    saveTable<EquipmentSlot, uint32_t>(config, "equipment", "slot_ids", "item_ids", equipment);
}

template <typename K, typename V>
std::unordered_map<K, V> parse(const config::ConfigTable& table, const std::string& key_name,
                               const std::string& value_name) {
    std::unordered_map<K, V> result;
    std::vector<V> keys;
    std::vector<V> values;

    using it_type = decltype(std::back_inserter(keys));

    table.arrayValue<V, it_type>({ key_name }, std::back_inserter(keys));
    table.arrayValue<V, it_type>({ value_name }, std::back_inserter(values));

    size_t size = std::min(keys.size(), values.size());
    for (size_t i = 0; i < size; ++i) {
        result[static_cast<K>(keys[i])] = values[i];
    }
    return result;
}

void Inventory::loadFrom(const config::ConfigTable& config) {
    if (config.table({ "inventory" }).has_value()) {
        items.clear();
        items = parse<uint32_t, uint32_t>(config.table({ "inventory" }).value(), "item_ids",
                                          "quantities");
    }

    if (config.table({ "equipment" }).has_value()) {
        equipment = parse<EquipmentSlot, uint32_t>(config.table({ "equipment" }).value(),
                                                   "slot_ids", "item_ids");
    }
}

bool Inventory::isEquipSlotOccupied(const EquipmentSlot slot) {
    return equipment[slot] != 0;
}