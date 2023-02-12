#include "npcs/NPC.h"

NPC::NPC(const config::Config& initialValues, const ResourceLoader& loader,
         const SfxService& sfxService)
    : Entity(initialValues, loader, sfxService), dialog_stage_(DialogStage::Init),
      dialog_progression_(0) {
    initDialog(initialValues);
}

NPC::~NPC() = default;

void NPC::update(sf::Time dTime) {
    updateAnimation(dTime, "idle");
}

void NPC::render(sf::RenderTarget& target) const {
    target.draw(this->sprite);
}

void NPC::move([[maybe_unused]] sf::Time dTime) {}

void NPC::initDialog(const config::Config& config) {
    initDialogStage(config, DialogStage::Init, "init");
    initDialogStage(config, DialogStage::QuestFinished, "quest_finished");
    initDialogStage(config, DialogStage::AfterQuest, "after_quest");
}

void NPC::initDialogStage(const config::Config& config, DialogStage stage,
                          const std::string& configString) {
    const auto& configTable = config.table({ configString });
    if (configTable.has_value()) {
        const std::vector<config::ConfigTable> dialog_entries =
            configTable->arrayOfTables({ "dialog" });
        for (const auto& table : dialog_entries) {
            auto dialog_id = table.value<uint32_t>({ "order_id" });
            auto dialog_text = table.value<std::string>({ "text" });
            dialog_map_[stage][dialog_id] = dialog_text;
        }
    }
}

const std::unordered_map<DialogStage, std::unordered_map<uint32_t, std::string>>&
NPC::getDialogMap() {
    return dialog_map_;
}

const std::string& NPC::getNextDialogText() {
    auto& current_dialog_stage = dialog_map_.at(dialog_stage_);
    if (current_dialog_stage.find(dialog_progression_ + 1) == current_dialog_stage.end()) {
        return dialog_terminator;
    } else {
        return current_dialog_stage.at(++dialog_progression_);
    }
}

void NPC::resetDialogStage() {
    dialog_progression_ = 0;
}

std::optional<std::reference_wrapper<Quest>> NPC::getQuest() {
    if (quest == nullptr) {
        return std::nullopt;
    }
    return *quest;
}

bool NPC::isQuestConditionFulfilled(
    [[maybe_unused]] const std::vector<std::reference_wrapper<Enemy>>& enemies) {
    return false;
}

void NPC::setDialogStage(DialogStage newStage) {
    dialog_stage_ = newStage;
}

bool NPC::isDialogStageFinished() {
    auto& current_dialog_stage = dialog_map_.at(dialog_stage_);
    return current_dialog_stage.find(dialog_progression_ + 1) == current_dialog_stage.end();
}

void NPC::saveTo(config::ConfigTable& target) const {
    target.set({ "dialog_stage" }, static_cast<int>(dialog_stage_));
    Entity::saveTo(target);

    if (quest != nullptr) {
        quest->saveTo(target);
    }
}

void NPC::loadFrom(const config::ConfigTable& config) {
    Entity::loadFrom(config);
    enableAnimation();
    setPosition(config.value<sf::Vector2f>({ "position" }));
    setDialogStage(static_cast<DialogStage>(config.value<int>({ "dialog_stage" })));
    sprite.setTextureRect(config.value<sf::IntRect>({ "texture_rect" }));

    if (quest != nullptr) {
        quest->loadFrom(config);
    }
}

bool NPC::isOnMap() const {
    return isAlive();
}

bool NPC::hasFurtherDialog() const {
    auto& current_dialog_stage = dialog_map_.at(dialog_stage_);
    return current_dialog_stage.find(dialog_progression_ + 1) != current_dialog_stage.end();
}