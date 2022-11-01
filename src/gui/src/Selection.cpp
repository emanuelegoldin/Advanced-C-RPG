#include "Selection.h"

Selection::Selection(std::vector<std::string> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font){
    this->background.setPosition(position);
    this->background.setSize(dimensions);

    for (auto &&item : items)
    {
        sf::Text selectionItem = {};
        selectionItem.setFont(font.font());
        selectionItem.setCharacterSize(30);
        selectionItem.setFillColor(sf::Color::Black);
        selectionItem.setString(item);
        this->items.push_back(selectionItem);
    }

    auto numberOfItems = this->items.size();
    auto offset = (this->background.getGlobalBounds().width / numberOfItems) / 2.f;
    auto index = 0;
    for (auto &&item : this->items){
        item.setPosition(sf::Vector2f{offset * (index + 1) - item.getGlobalBounds().width / 2.f,
             this->background.getPosition().y + 50.f});
        index++;
    }
    
}

Selection::~Selection(){}

void Selection::update(sf::Vector2f translation, int selectionAdjustment){
    this->cursorPos.x += translation.x;
    this->cursorPos.y += translation.y;
    this->curSelection += selectionAdjustment;
}

void Selection::render(sf::RenderTarget& target){
    target.draw(this->background);
    for (auto item : this->items)
        target.draw(item);
}
