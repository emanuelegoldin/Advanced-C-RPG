#ifndef INVENTORYDIALOG_H
#define INVENTORYDIALOG_H


#include "UiComponent.h"
#include "Button.h"
#include "ResourceLoader.h"
#include "ItemLoader.h"

class InventoryDialog : public UiComponent {
private:
    sf::RectangleShape mainFrame;
    Item& sword;
    Item& hammer;
    Item& axe;

public:
    InventoryDialog(sf::Vector2f position, sf::Vector2f dimensions, const sf::Font& font, ItemLoader& itemLoader);
    ~InventoryDialog() override;

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() override;
};


#endif //INVENTORYDIALOG_H
