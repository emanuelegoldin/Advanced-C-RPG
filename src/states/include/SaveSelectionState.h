#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "SelectionDialog.h"

#include "Config.h"
#include "ResourceLoader.h"

#include "Save.h"

#include "State.h"

struct SaveSelectionBackground {
    const sf::Texture& texture;
    const sf::Color fill_color;
};

class SaveSelectionState : public State {
  public:
    enum class SelectionMode : uint32_t { Save, Load };

  private:
    static inline const std::string save_prefix{ "save" };

  public:
    explicit SaveSelectionState(const StateResources& resources,
                                const SaveSelectionBackground& background,
                                std::optional<Save>& target_save, SelectionMode mode);

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;

  private:
    static std::vector<Save> findSaves(const std::filesystem::path& path);
    static Save createNewSave(const std::filesystem::path& path);

    void resetSave();

    bool isSelectionFinished() const;
    void handleSelection();

  private:
    const SelectionMode mode_;
    const std::vector<Save> available_saves_;
    std::optional<Save>& save_;

    const sf::Texture background_texture_;
    sf::RectangleShape background_;
    SelectionDialog dialog_;
};
