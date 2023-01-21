#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader)
    : Item(itemConfig, loader) {}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem(Player& player) {
    if (player.canHeal()) {
        player.heal(5);
        Item::useItem(player);
    }
}
