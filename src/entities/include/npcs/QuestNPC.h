#pragma once

#include "NPC.h"

class QuestNPC : public NPC {
  private:
  public:
    QuestNPC(const config::Config& initialValues, const ResourceLoader& loader,
             const SfxService& sfxService);

    bool
    isQuestConditionFulfilled(const std::vector<std::reference_wrapper<Enemy>>& enemies) override;
};
