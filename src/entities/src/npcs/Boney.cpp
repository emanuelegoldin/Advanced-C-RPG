#include "npcs/Boney.h"


Boney::Boney(const config::Config& initialValues, const ResourceLoader& loader,
             const SfxService& sfxService) : NPC(initialValues, loader, sfxService) {
    quest = std::make_unique<Quest>(initialValues);
    initDialog(initialValues);
}

bool Boney::isQuestConditionFulfilled(std::vector<std::reference_wrapper<Enemy>>& enemies) {
    int counter = 0;
    for (auto& entity : enemies) {
        if (entity.get().getQuestId() == getQuest().getQuestId()) {
            if (entity.get().isOnMap()) {
                counter++;
            }
        }
    }
    return counter == 0;
}