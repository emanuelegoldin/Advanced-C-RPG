#ifndef INVENTORYDIALOG_H
#define INVENTORYDIALOG_H


#include "UiComponent.h"
#include "Button.h"
#include "ItemCell.h"
#include "ResourceLoader.h"
#include "ItemLoader.h"
#include "Player.h"

class InventoryDialog : public UiComponent {
private:
    enum class InventoryDialogState { Shown, Hidden };
    InventoryDialogState state = InventoryDialogState::Hidden;
    sf::RectangleShape mainFrame;
    sf::RectangleShape inventoryGrid;
    sf::RectangleShape playerRect;
    const sf::Sprite& playerSprite;
    const Player& player;
    const ItemLoader& itemLoader;
    sf::Font font;
    bool isScaled = false;

    inline static sf::Vector2f playerCharPosition = { 54, 34 };
    inline static sf::Vector2f playerCharSize = { 52, 72 };
    inline static sf::Vector2f playerCharPadding = { 5, 5 };
    inline static sf::Vector2f firstItemPosition = { 168, 16 };
    inline static sf::Vector2f spacingBetweenCells = { 6, 6 };
    inline static int numOfRows = 3;
    inline static int numOfCols = 6;
    inline static int cellWidth = 32;
    inline static int cellHeight = 32;

public:
    InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const ItemLoader& itemLoader, const Player& player, const config::Config& initialValues, const ResourceLoader &loader);
    ~InventoryDialog() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
    void resetState() override;
    void handleEvent(const sf::Event &event) override;

    void scaleInventoryUi(sf::Vector2f scaleVector);
    void scaleChildren(sf::Vector2f scaleVector);
    sf::Vector2f getScaleVector(const sf::RenderTarget &target);
    void updateItemCells();

    void initItemCells();
};


#endif //INVENTORYDIALOG_H
