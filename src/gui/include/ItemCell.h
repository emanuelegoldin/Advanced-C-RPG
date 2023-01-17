#ifndef ITEMCELL_H
#define ITEMCELL_H


#include "UiComponent.h"

class ItemCell : public UiComponent {
private:
    enum class ItemCellState { Default, Hover, Active };
    ItemCellState state = ItemCellState::Default;
    sf::RectangleShape shape;
    uint32_t itemId;
    uint32_t itemQuantity = 0;
    sf::Sprite itemSprite;
    sf::Text itemCountText;
    sf::Texture itemSelectTexture;
    const sf::Color hoverColor = sf::Color(0,0,0,50);
    const sf::Color activeColor = sf::Color(128, 0, 0);
    bool hasBeenPressed = false;
    inline static const int fontSize = 14;
    inline static const float fontOutlineThickness = 2;

public:
    ItemCell(sf::Vector2f position, sf::Vector2f dimensions, uint32_t itemId, uint32_t itemCount, const sf::Texture& itemSelectTexture, const sf::Font &font);
    ~ItemCell() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
    void resetState() override;
    void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) override;
    void handleEvent(const sf::Event &event) override;
    uint32_t getContainedItemId() override;
    void updateContainedItem(uint32_t itemId, const sf::Sprite& sprite, uint32_t quantity) override;
};


#endif
