#pragma once

#include "Entity.h"
#include "QuestStateEnum.h"
#include "Quest.h"
#include "enemies/Slime.h"
#include "DialogStage.h"

class NPC : public Entity{
private:
    DialogStage dialog_stage_;
    uint32_t dialog_progression_;
    std::unordered_map<DialogStage, std::unordered_map<uint32_t, std::string>> dialog_map_;

    void initDialogStage(const config::Config& config, DialogStage stage, const std::string& configString);

protected:
    std::unique_ptr<Quest> quest;

public:
    NPC(const config::Config& initialValues, const ResourceLoader& loader,
        const SfxService& sfxService);
    ~NPC() override;

    inline static const std::string dialog_terminator = "[[end_of_dialog]]";

    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) const override;
    void move(sf::Time dTime) override;
    bool isOnMap() const override;
    void saveTo(config::ConfigTable &target) const override;
    void loadFrom(const config::ConfigTable &config) override;

    const std::unordered_map<DialogStage, std::unordered_map<uint32_t, std::string>>& getDialogMap();
    void setDialogStage(DialogStage newStage);
    const std::string& getNextDialogText();
    void initDialog(const config::Config& config);
    void resetDialogStage();
    std::optional<std::reference_wrapper<Quest>> getQuest();
    bool isDialogStageFinished();
    bool hasFurtherDialog() const;

    virtual bool isQuestConditionFulfilled(const std::vector<std::reference_wrapper<Enemy>>& enemies);
};
