#pragma once


#include "Armor.h"

class BodyArmor : public Armor {
public:
    BodyArmor(const config::ConfigTable &itemConfig, const ResourceLoader &loader, const SfxService& sfxService);
};
