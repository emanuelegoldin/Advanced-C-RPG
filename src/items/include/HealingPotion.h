#ifndef HEALINGPOTION_H
#define HEALINGPOTION_H

#include "Item.h"

class HealingPotion : public Item {
private:
public:
    HealingPotion(const config::ConfigTable &itemConfig, const ResourceLoader &loader);
    ~HealingPotion();

    void useItem(Entity& entity) override;
};


#endif
