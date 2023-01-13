#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"

class Weapon : public Item {
private:
public:
    Weapon(const config::ConfigTable& itemConfig, const ResourceLoader& loader);

    void useItem(Player& player) override;
};

#endif