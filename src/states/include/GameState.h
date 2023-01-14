#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>

#include "Config.h"
#include "GameMap.h"
#include "Player.h"
#include "State.h"

#include "InventoryDialog.h"
#include "ItemLoader.h"
#include "enemies/Slime.h"

#include "Save.h"

class GameState : public State {
  private:
    inline static const std::string default_save_name{ "save" };

  private:
    uint32_t combat_cooldown = 0;

    bool showInventory = false;
    bool debugEnabled;
    sf::Vector2u windowSize;

    GameMap gameMap;
    Player player;
    ItemLoader itemLoader;

    sf::View view;
    sf::RenderTexture renderTexture;
    sf::Sprite renderSprite;

    std::unique_ptr<Slime> enemy;

    const Save default_save;
    std::optional<Save> save_state;

    // Ui Elements
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string inventory_dialog = "INVENTORY_DIALOG";

    // Functions
    void initDeferredRender();
    void initView();
    void updateView();
    void checkForEnemyCollision();
    void interactWithItem();

    void updateCombatCooldown();
    void activateCombatCooldown();
    bool isCombatCooldownActive() const;

  public:
    explicit GameState(const StateConfig& config);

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

    void loadSave();
    void loadSave(const Save& save);
    void save() const;
};

#endif
