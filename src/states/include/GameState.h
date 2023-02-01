#pragma once

#include <optional>

#include "Config.h"
#include "GameMap.h"
#include "Player.h"

#include "PauseMenuState.h"
#include "State.h"

#include "DialogBox.h"
#include "InventoryDialog.h"
#include "ItemLoader.h"
#include "TimedUi.h"
#include "enemies/Slime.h"

#include "Save.h"
#include "InteractDialog.h"

class GameState : public State {
  private:
    inline static const std::string inventory_dialog = "INVENTORY_DIALOG";

  private:
    uint32_t combat_cooldown = 0;

    bool showInventory = false;
    bool debugEnabled;
    sf::Vector2u windowSize;

    GameMap gameMap;
    Player player;
    ItemLoader itemLoader;
    sf::Music music;
    sf::Sound sfx;

    sf::View view;
    sf::RenderTexture renderTexture;
    sf::Sprite renderSprite;

    DialogBox stats_dialog_;
    DialogBox npc_dialog_;
    TimedUi<DialogBox> message_dialog_;
    InteractDialog interaction_dialog_;

    MenuResult pause_result_;

    // Ui Elements
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;

    // Functions
    void initDeferredRender();
    void initView();
    void updateView();
    void checkForEnemyCollision();
    std::optional<std::reference_wrapper<std::unique_ptr<NPC>>> checkForNPCCollision();
    std::optional<std::reference_wrapper<std::unique_ptr<Item>>> checkForItemCollision();
    void interactWithItem();
    void interactWithNPC(const sf::Event& event);
    void initStatsDialog();
    void showStatsDialog(sf::RenderTarget& target);
    void playSfx(const std::string& sfxName);

    void showMessage(const std::string& message);

    void showPauseMenu();
    void handlePauseMenuResult();

    void showNPCDialog(sf::RenderTarget& target);
    void updateNPCDialog(std::unique_ptr<NPC>& npc);

    void updateCombatCooldown();
    void activateCombatCooldown();
    bool isCombatCooldownActive() const;

  public:
    explicit GameState(const StateResources& resources);

    // Functions
    const Player& getPlayer() const;

    void pause() override;
    void resume() override;
    void update(sf::Time dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, sf::Time dTime) override;

    void initInventoryDialog();
    void showInventoryDialog(sf::RenderTarget& target);
    void hideInventoryDialog();

    void loadSave(const Save& save);
    void save(const Save& save);
};
