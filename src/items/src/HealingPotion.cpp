#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader) : Item(itemConfig, loader) {

}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem(Player& player) {
    //TODO replace with real entity functions
    player.setHealth(player.health + 5);
    Item::useItem(player);
}
