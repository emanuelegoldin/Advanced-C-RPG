#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader, uint32_t healing) : Item(itemConfig, loader), healing(healing) {

}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem(Player& player) {
    player.setHp(player.getHp() + healing);
    Item::useItem(player);
}
