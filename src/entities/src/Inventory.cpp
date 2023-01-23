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

void Inventory::saveTo(config::ConfigTable& config) const {
    auto table = config.createTable({ "inventory" });

    std::vector<uint32_t> item_ids;
    std::vector<uint32_t> quantities;

    for (auto [id, quantity] : items) {
        item_ids.emplace_back(id);
        quantities.emplace_back(quantity);
    }

    table.setArray({ "item_ids" }, item_ids.begin(), item_ids.end());
    table.setArray({ "quantities" }, quantities.begin(), quantities.end());

    auto equipment_table = config.createTable({ "equipment" });
    std::vector<uint32_t> slot_ids;
    item_ids.clear();

    for (auto [slot_id, item_id] : equipment) {
        slot_ids.emplace_back(static_cast<int>(slot_id));
        item_ids.emplace_back(item_id);
    }

    equipment_table.setArray({ "slot_ids" }, slot_ids.begin(), slot_ids.end());
    equipment_table.setArray({ "item_ids" }, item_ids.begin(), item_ids.end());
}

template <typename K, typename V>
std::unordered_map<K, V> parse(const config::ConfigTable& table, const std::string& key_name,
                               const std::string& value_name) {}

void Inventory::loadFrom(const config::ConfigTable& config) {
    auto optional_table = config.table({ "inventory" });

    if (optional_table.has_value()) {
        items.clear();
        auto table = optional_table.value();

        std::vector<uint32_t> item_ids;
        std::vector<uint32_t> quantities;

        using it_type = decltype(std::back_inserter(item_ids));

        table.arrayValue<uint32_t, it_type>({ "item_ids" }, std::back_inserter(item_ids));
        table.arrayValue<uint32_t, it_type>({ "quantities" }, std::back_inserter(quantities));

        size_t size = std::min(item_ids.size(), quantities.size());
        for (size_t i = 0; i < size; ++i) {
            uint32_t id = item_ids[i];
            uint32_t amount = quantities[i];

            items[id] = amount;
        }
    }
    // Load equipped item
    auto optional_equipment = config.table({ "equipment" });

    if (optional_equipment.has_value()) {
        auto table = optional_equipment.value();

        std::vector<uint32_t> slot_ids;
        std::vector<uint32_t> equipment_ids;

        using it_type = decltype(std::back_inserter(equipment_ids));

        table.arrayValue<uint32_t, it_type>({ "slot_ids" }, std::back_inserter(slot_ids));
        table.arrayValue<uint32_t, it_type>({ "item_ids" }, std::back_inserter(equipment_ids));

        size_t size = std::min(equipment_ids.size(), slot_ids.size());
        for (size_t i = 0; i < size; ++i) {
            uint32_t id = equipment_ids[i];
            auto slot = static_cast<EquipmentSlot>(slot_ids[i]);
            equipment[slot] = id;
        }
    }
}
