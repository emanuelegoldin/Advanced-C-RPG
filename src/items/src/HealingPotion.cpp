#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader,
                             uint32_t healing)
    : Item(itemConfig, loader), healing(healing) {}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem([[maybe_unused]] Player& player,
                            [[maybe_unused]] Entity& targetEntity) {}

void HealingPotion::useItem(Player& player) {
    if (player.canHeal()) {
        player.heal(healing);
        Item::useItem(player);
    }
}
