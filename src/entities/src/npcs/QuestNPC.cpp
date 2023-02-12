#include "npcs/QuestNPC.h"

QuestNPC::QuestNPC(const config::Config& initialValues, const ResourceLoader& loader,
                   const SfxService& sfxService)
    : NPC(initialValues, loader, sfxService) {
    quest = std::make_unique<Quest>(initialValues);
    initDialog(initialValues);
}

bool QuestNPC::isQuestConditionFulfilled(
    const std::vector<std::reference_wrapper<Enemy>>& enemies) {
    int counter = 0;
    for (auto& enemy : enemies) {
        if (quest != nullptr && enemy.get().getQuestId() == quest->getQuestId()) {
            if (enemy.get().isOnMap()) {
                counter++;
            }
        }
    }
    return counter == 0;
}