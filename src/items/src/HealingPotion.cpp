#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader,
                             const SfxService& sfxService, uint32_t healing)
    : Item(itemConfig, loader, sfxService), healing(healing) {}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem(Player& player) {
    if (player.canHeal()) {
        player.heal(healing);
        Item::useItem(player);
    }
}
