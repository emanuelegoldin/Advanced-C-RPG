#pragma once

#include "NPC.h"

class Boney : public NPC {
private:
public:
    Boney(const config::Config& initialValues, const ResourceLoader& loader,
          const SfxService& sfxService);

    bool isQuestConditionFulfilled(const std::vector<std::reference_wrapper<Enemy>>& enemies) override;
};
