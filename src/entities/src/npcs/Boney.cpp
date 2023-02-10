#include "npcs/Boney.h"


Boney::Boney(const config::Config& initialValues, const ResourceLoader& loader,
             const SfxService& sfxService) : NPC(initialValues, loader, sfxService) {
    quest = std::make_unique<Quest>(initialValues);
    initDialog(initialValues);
}

bool Boney::isQuestConditionFulfilled(const std::vector<std::reference_wrapper<Enemy>>& enemies) {
    int counter = 0;
    for (auto& enemy : enemies) {
        if (enemy.get().getQuestId() == getQuest().getQuestId()) {
            if (enemy.get().isOnMap()) {
                counter++;
            }
        }
    }
    return counter == 0;
}