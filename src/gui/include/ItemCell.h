#ifndef ITEMCELL_H
#define ITEMCELL_H


#include "UiComponent.h"

class ItemCell : public UiComponent {
private:
    enum class ItemCellState { Default, Hover, Active };
    ItemCellState state = ItemCellState::Default;
    sf::RectangleShape shape;
    sf::Sprite itemSprite;
    sf::Text itemCountText;
    sf::Color hoverColor = sf::Color::Green;
    sf::Color activeColor = sf::Color::Red;

public:
    ItemCell(sf::Vector2f position, sf::Vector2f dimensions, sf::Sprite itemSprite, uint32_t itemCount, const sf::Font &font);
    ~ItemCell() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;

    void scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) override;
};


#endif
