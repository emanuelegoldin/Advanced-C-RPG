#include "npcs/Boney.h"


Boney::Boney(const config::Config& initialValues, const ResourceLoader& loader,
             const SfxService& sfxService) : NPC(initialValues, loader, sfxService) {
    quest = std::make_unique<Quest>(initialValues);
    initDialog(initialValues);
}

bool Boney::isQuestConditionFulfilled(std::vector<std::unique_ptr<Slime>>& slimes) {
    int counter = 0;
    for (auto& slime : slimes) {
        if (slime->getQuestId() == getQuest().getQuestId()) {
            if (slime->isAlive()) {
                counter++;
            }
        }
    }
    return counter == 0;
}