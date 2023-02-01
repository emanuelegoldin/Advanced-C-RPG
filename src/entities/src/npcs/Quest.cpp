#include "npcs/Quest.h"


Quest::Quest(const config::Config& initialValues) :
        quest_id_(initialValues.value<uint32_t>({ "quest", "id" })),
        quest_state_(QuestState::NotStarted) {
    quest_item_reward_ = std::pair<uint32_t, uint32_t>(
            initialValues.value<uint32_t>({ "quest", "reward_item_id" }),
            initialValues.value<uint32_t>({ "quest", "reward_item_quantity" })
    );
}

uint32_t Quest::getQuestId() const {
    return quest_id_;
}

QuestState Quest::getQuestState() const {
    return quest_state_;
}

QuestState Quest::setQuestState(QuestState newQuestState) {
    quest_state_ = newQuestState;
    return quest_state_;
}

std::optional<std::pair<uint32_t, uint32_t>> Quest::getQuestReward() const {
    return quest_item_reward_;
}

void Quest::saveTo(config::ConfigTable &target) const {
    target.set({ "quest_state" }, static_cast<int>(quest_state_));
}

void Quest::loadFrom(const config::ConfigTable &config) {
    setQuestState(static_cast<QuestState>(config.value<int>({ "quest_state" })));
}

