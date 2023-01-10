#include "HealingPotion.h"

HealingPotion::HealingPotion(const config::ConfigTable& itemConfig, const ResourceLoader& loader) : Item(itemConfig, loader) {

}

HealingPotion::~HealingPotion() = default;

void HealingPotion::useItem(Entity& entity) {
    //TODO replace with real entity functions
//    std::cout << entity.health << std::endl;
    entity.setHealth(entity.health + 5);
//    std::cout << entity.health << std::endl;
}
