#pragma once


#include "Armor.h"

class HeadArmor : public Armor {
public:
    HeadArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader, const SfxService& sfxService);
};
