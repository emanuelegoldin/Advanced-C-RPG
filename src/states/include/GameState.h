#pragma once

#include <optional>

#include "Config.h"
#include "GameMap.h"
#include "Player.h"
#include "State.h"

#include "DialogBox.h"
#include "InventoryDialog.h"
#include "ItemLoader.h"
#include "enemies/Slime.h"


class GameState : public State {
  private:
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
    DialogBox stats_dialog_;

    // Ui Elements
    std::map<std::string, std::unique_ptr<UiComponent>> ui_components;
    inline static const std::string inventory_dialog = "INVENTORY_DIALOG";

    // Functions
    void initDeferredRender();
    void initView();
    void updateView();
    void checkForEnemyCollision();
    void interactWithItem();
    void initStatsDialog();
    void showStatsDialog(sf::RenderTarget& target);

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
};
