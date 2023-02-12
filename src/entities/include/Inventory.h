#pragma once

#include "ConfigTable.h"
#include "GameObject.h"
#include "EquipmentSlotEnum.h"
#include "Saveable.h"

class Inventory : public Saveable {
  private:
    // Key: Item ID; Value: Quantity
    std::unordered_map<uint32_t, uint32_t> items;
    static inline const uint32_t max_stack_size = 99;

    std::unordered_map<EquipmentSlot, uint32_t> equipment;

    static uint32_t calcNewItemStackSizeAdd(uint32_t currentSize, uint32_t quantityToAdd);
    static uint32_t calcNewItemStackSizeSubtract(uint32_t currentSize, uint32_t quantityToSubtract);

  public:
    Inventory();
    virtual ~Inventory() {}

    static inline const uint32_t no_item = 0;

    uint32_t addItemsToInventory(uint32_t itemId, uint32_t quantity);
    uint32_t removeItemsFromInventory(uint32_t itemId, uint32_t quantity);
    bool canUseItem(uint32_t itemId) const;
    const std::unordered_map<uint32_t, uint32_t>& getAllItems() const;
    uint32_t getItemQuantity(uint32_t itemId) const;

    uint32_t equipItem(EquipmentSlot equipmentSlot, uint32_t itemId);
    uint32_t unequipItem(uint32_t itemId);
    const std::unordered_map<EquipmentSlot, uint32_t>& getEquippedItems() const;

    bool isEquipSlotOccupied(const EquipmentSlot slot);

    void saveTo(config::ConfigTable& config) const override;
    void loadFrom(const config::ConfigTable& config) override;
};
