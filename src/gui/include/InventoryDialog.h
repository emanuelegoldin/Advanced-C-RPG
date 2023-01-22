#pragma once

#include "Button.h"
#include "InventoryItemInfoBox.h"
#include "ItemCell.h"
#include "ItemLoader.h"
#include "Player.h"
#include "ResourceLoader.h"
#include "UiComponent.h"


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
    const config::Config& configValues;
    const ResourceLoader& loader;
    const sf::Texture& itemSelectedTexture;
    sf::Font font;
    std::unique_ptr<InventoryItemInfoBox> itemInfoBox;
    bool isScaled = false;
    std::string active_item_cell;

    inline static const float max_inventory_width = 1200;
    inline static const sf::Vector2f player_char_position = { 54, 34 };
    inline static const sf::Vector2f player_char_size = { 52, 72 };
    inline static const sf::Vector2f player_char_padding = { 5, 5 };
    inline static const sf::Vector2f first_item_position = { 168, 16 };
    inline static const sf::Vector2f spacing_between_cells = { 6, 6 };
    inline static const std::string inventory_cell_id_prefix = "INVENTORY_CELL_";
    inline static const std::string equipment_cell_id_prefix = "EQUIPMENT_CELL_";
    inline static const sf::Vector2f head_armor_cell_position = { 16, 16 };
    inline static const std::string head_armor_cell_id = equipment_cell_id_prefix + "ARMOR_HEAD";
    inline static const sf::Vector2f body_armor_cell_position = { 16, 54 };
    inline static const std::string body_armor_cell_id = equipment_cell_id_prefix + "ARMOR_BODY";
    inline static const sf::Vector2f leg_armor_cell_position = { 16, 92 };
    inline static const std::string leg_armor_cell_id = equipment_cell_id_prefix + "ARMOR_LEG";
    inline static const sf::Vector2f weapon_cell_position = { 112, 16 };
    inline static const std::string weapon_cell_id = equipment_cell_id_prefix + "WEAPON";
    inline static const int num_of_rows = 3;
    inline static const int num_of_cols = 6;
    inline static const int cell_width = 32;
    inline static const int cell_height = 32;
    inline static const std::string item_info_box_id = "INVENTORY_ITEM_INFO_BOX";

  public:
    InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const ItemLoader& itemLoader,
                    Player& player, const config::Config& initialValues,
                    const ResourceLoader& loader);
    ~InventoryDialog() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() const override;
    void resetState() override;
    void handleEvent(const sf::Event& event) override;

    void scaleInventoryUi(sf::Vector2f scaleVector);
    void scaleUiItemCells(sf::Vector2f scaleVector);
    void scaleUiArmorCells(sf::Vector2f scaleVector);
    void scaleUiItemInfoBox(sf::Vector2f scaleVector);
    sf::Vector2f getScaleVector(const sf::RenderTarget& target);
    void updateItemCells();
    void updateArmorCells();
    void updateArmorCell(EquipmentSlot target_slot, const std::string& target_cell_id);

    void initArmorCells();
    void initItemCells();
};
