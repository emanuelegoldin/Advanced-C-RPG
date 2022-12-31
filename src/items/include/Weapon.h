#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"

class Weapon : public Item {
private:
public:
    Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader);
    ~Weapon() override;

    uint16_t damage = 10;
};

#endif