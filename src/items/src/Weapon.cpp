#include "../include/Weapon.h"

Weapon::Weapon(const config::ConfigTable &itemConfig, const ResourceLoader &loader) : Item(itemConfig, loader) {

}

Weapon::~Weapon() = default;
