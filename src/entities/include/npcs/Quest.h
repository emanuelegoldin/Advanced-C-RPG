#pragma once

#include "GameObject.h"
#include "QuestStateEnum.h"

class Quest : Saveable {
private:
    uint32_t quest_id_;
    QuestState quest_state_;
    std::optional<std::pair<uint32_t, uint32_t>> quest_item_reward_;

public:
    explicit Quest(const config::Config& initialValues);
    virtual ~Quest() = default;

    uint32_t getQuestId() const;
    QuestState getQuestState() const;
    QuestState setQuestState(QuestState newState);
    std::optional<std::pair<uint32_t, uint32_t>> getQuestReward() const;

    void saveTo(config::ConfigTable &target) const override;
    void loadFrom(const config::ConfigTable &config) override;
};
