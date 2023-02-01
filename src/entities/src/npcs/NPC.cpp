#include "npcs/NPC.h"

NPC::NPC(const config::Config& initialValues, const ResourceLoader& loader,
         const SfxService& sfxService) : CollidableEntity(initialValues, loader, sfxService),
         id(initialValues.value<uint32_t>({ "npc", "id" })),
         dialog_stage_(DialogStage::Init),
         dialog_progression_(0) {
    initDialog(initialValues);
}

NPC::~NPC() = default;

void NPC::update(sf::Time dTime) {
    updateAnimation(dTime, "idle");
}

void NPC::render(sf::RenderTarget &target) const {
    target.draw(this->sprite);
}

void NPC::move([[maybe_unused]] sf::Time dTime) {}

const uint32_t& NPC::getId() const {
    return id;
}

void NPC::initDialog(const config::Config& config) {
    const std::vector<config::ConfigTable> init_dialog_entries = config.arrayOfTables({ "dialog" });

    for (const auto& table : init_dialog_entries) {
        auto dialog_id = table.value<uint32_t>({ "order_id" });
        auto dialog_text = table.value<std::string>({ "text" });
        auto dialog_stage = table.value<std::string>({ "stage" });
        if (dialog_stage == "init") {
            dialog_map_[DialogStage::Init][dialog_id] = dialog_text;
        } else if (dialog_stage == "quest_finished") {
            dialog_map_[DialogStage::QuestFinished][dialog_id] = dialog_text;
        } else if (dialog_stage == "after_quest") {
            dialog_map_[DialogStage::AfterQuest][dialog_id] = dialog_text;
        }
    }
}

const std::unordered_map<DialogStage, std::unordered_map<uint32_t, std::string>>& NPC::getDialogMap() {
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

Quest& NPC::getQuest() {
    return *quest;
}


bool NPC::isQuestConditionFulfilled([[maybe_unused]] std::vector<std::unique_ptr<Slime>>& slimes) {
    return false;
}

void NPC::setDialogStage(DialogStage newStage) {
    dialog_stage_ = newStage;
}

bool NPC::isDialogStageFinished() {
    auto& current_dialog_stage = dialog_map_.at(dialog_stage_);
    return current_dialog_stage.find(dialog_progression_ + 1) == current_dialog_stage.end();
}

void NPC::saveTo(config::ConfigTable &target) const {
    target.set({ "position" }, getPosition());
    target.set({ "dialog_stage" }, static_cast<int>(dialog_stage_));

    sf::IntRect texture_rect{ sprite.getTextureRect() };
    target.set({ "texture_rect" }, std::move(texture_rect));
}

void NPC::loadFrom(const config::ConfigTable &config) {
    enableAnimation();
    setPosition(config.value<sf::Vector2f>({ "position" }));
    setDialogStage(static_cast<DialogStage>(config.value<int>({ "dialog_stage" })));
    sprite.setTextureRect(config.value<sf::IntRect>({ "texture_rect" }));
}
