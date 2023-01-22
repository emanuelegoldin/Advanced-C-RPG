#include "SaveSelectionState.h"

#include <fmt/core.h>

SaveSelectionState::SaveSelectionState(const StateResources& resources,
                                       const SaveSelectionBackground& background,
                                       std::optional<Save>& target_save, SelectionMode mode)
    : State(resources), mode_{ mode }, available_saves_{ findSaves(gameConfig().rootPath()) },
      save_{ target_save }, background_texture_{ background.texture },
      background_{ static_cast<sf::Vector2f>(resources.window.getSize()) }, dialog_{
          window().getSize(), mode == SelectionMode::Save, stateConfig("save_selection"), loader()
      } {
    resetSave();

    background_.setTexture(&background_texture_);
    background_.setFillColor(background.fill_color);

    dialog_.setInfoText(fmt::format("Found {} save(s)", available_saves_.size()));
    dialog_.setSelectionElements(available_saves_.begin(), available_saves_.end(),
                                 [](const Save& save) { return save.path().filename().string(); });
}

void SaveSelectionState::pause() {
    status = StateStatus::Paused;
}

void SaveSelectionState::resume() {
    status = StateStatus::Running;
}

void SaveSelectionState::update([[maybe_unused]] sf::Time dTime) {
    updateMousePositions(std::nullopt);
    dialog_.update(mousePosView, mousePosWindow);

    if (isSelectionFinished()) {
        handleSelection();
    }
}

void SaveSelectionState::render(sf::RenderTarget& target) {
    target.draw(background_);
    dialog_.renderSelfAndChildren(target);
}

void SaveSelectionState::handleEvent(const sf::Event& event, [[maybe_unused]] sf::Time dTime) {
    dialog_.handleEvent(event);
}

void SaveSelectionState::resetSave() {
    save_.reset();
}

bool SaveSelectionState::isSelectionFinished() const {
    return !dialog_.isActive();
}

void SaveSelectionState::handleSelection() {
    bool selection_cancelled = dialog_.isSelectionCancelled();
    bool selection_create_new = dialog_.isCreateNewSelected();
    std::optional<size_t> selection_index = dialog_.selectionIndex();

    if (!selection_cancelled) {
        if (selection_create_new) {
            save_.emplace(createNewSave(gameConfig().rootPath()));
        } else {
            save_.emplace(available_saves_[selection_index.value()]);
        }
    }

    status = StateStatus::Finished;
}

std::vector<Save> SaveSelectionState::findSaves(const std::filesystem::path& path) {
    const std::filesystem::path query_path = path.empty() ? std::filesystem::current_path() : path;

    std::vector<Save> result;
    for (const auto& entry : std::filesystem::directory_iterator{ query_path }) {
        if (entry.is_directory() && entry.path().filename().string().starts_with(save_prefix)) {
            Save save{ entry.path() };
            if (save.exists()) {
                result.emplace_back(save);
            }
        }
    }

    // sort saves by name
    std::sort(result.begin(), result.end(), [](const Save& s1, const Save& s2) {
        return s1.path().filename().string() < s2.path().filename().string();
    });

    return result;
}

Save SaveSelectionState::createNewSave(const std::filesystem::path& path) {
    for (size_t i = 0; true; ++i) {
        const std::string save_directory = fmt::format("{}_{}", save_prefix, i);
        const std::filesystem::path save_path = path / save_directory;
        Save new_save{ save_path };

        if (!new_save.exists()) {
            return new_save;
        }
    }
}
