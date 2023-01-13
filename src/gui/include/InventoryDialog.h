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
    Player& player;
    const ItemLoader& itemLoader;
    sf::Font font;
    bool isScaled = false;

    inline static sf::Vector2f playerCharPosition = { 54, 34 };
    inline static sf::Vector2f playerCharSize = { 52, 72 };
    inline static sf::Vector2f playerCharPadding = { 5, 5 };
    inline static sf::Vector2f firstItemPosition = { 168, 16 };
    inline static sf::Vector2f spacingBetweenCells = { 6, 6 };
    inline static std::string inventoryCellIdPrefix = "INVENTORY_CELL_";
    inline static std::string equipmentCellIdPrefix = "EQUIPMENT_CELL_";
    inline static sf::Vector2f headArmorCellPosition = { 16, 16 };
    inline static std::string headArmorCellId = equipmentCellIdPrefix + "ARMOR_HEAD";
    inline static sf::Vector2f bodyArmorCellPosition = { 16, 54 };
    inline static std::string bodyArmorCellId = equipmentCellIdPrefix + "ARMOR_BODY";
    inline static sf::Vector2f legArmorCellPosition = { 16, 92 };
    inline static std::string legArmorCellId = equipmentCellIdPrefix + "ARMOR_LEG";
    inline static sf::Vector2f weaponCellPosition = { 112, 16 };
    inline static std::string weaponCellId = equipmentCellIdPrefix + "WEAPON";
    inline static int numOfRows = 3;
    inline static int numOfCols = 6;
    inline static int cellWidth = 32;
    inline static int cellHeight = 32;

public:
    InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const ItemLoader& itemLoader, Player& player, const config::Config& initialValues, const ResourceLoader &loader);
    ~InventoryDialog() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
    void resetState() override;
    void handleEvent(const sf::Event &event) override;

    void scaleInventoryUi(sf::Vector2f scaleVector);
    void scaleUiItemCells(sf::Vector2f scaleVector);
    void scaleUiArmorCells(sf::Vector2f scaleVector);
    sf::Vector2f getScaleVector(const sf::RenderTarget &target);
    void updateItemCells();
    void updateArmorCells();

    void initArmorCells();
    void initItemCells();
};


#endif //INVENTORYDIALOG_H
