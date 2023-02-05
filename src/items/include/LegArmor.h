#pragma once


#include "Armor.h"

class LegArmor : public Armor {
public:
    LegArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader, const SfxService& sfxService);
};
