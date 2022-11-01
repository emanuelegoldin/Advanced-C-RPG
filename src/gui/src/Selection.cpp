#include "Selection.h"

Selection::Selection(std::vector<std::string> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font)
    :   background(dimensions),
        origin(position)
{
    this->background.setPosition(origin);

    this->cursor.setPosition({
        origin.x + 10.f + (this->background.getGlobalBounds().width/2.f) * this->curSelection,
        origin.y + this->background.getGlobalBounds().height/2.f});
    this->cursor.setSize({10.f, 10.f});
    this->cursor.setFillColor(sf::Color::Black);

    for (auto &&item : items)
    {
        sf::Text selectionItem = {};
        selectionItem.setFont(font.font());
        selectionItem.setCharacterSize(30);
        selectionItem.setFillColor(sf::Color::Black);
        selectionItem.setOutlineColor(sf::Color::Red);
        selectionItem.setOutlineThickness(5);
        selectionItem.setString(item);
        this->items.push_back(selectionItem);
    }

    auto numberOfItems = this->items.size();
    auto offset = (this->background.getGlobalBounds().width / numberOfItems);
    auto padding = this->background.getGlobalBounds().width / 3.f;
    auto index = 0;
    for (auto &&item : this->items){
        item.setPosition({origin.x + padding + offset * index - item.getGlobalBounds().width / 2.f,
             origin.y + this->background.getGlobalBounds().height / 2.f - item.getGlobalBounds().height / 2.f});
        index++;
    }
    
}

Selection::~Selection(){}

void Selection::update(){
    this->cursor.setPosition({
        origin.x + 10.f + (this->background.getGlobalBounds().width/2.f) * this->curSelection,
        origin.y + this->background.getGlobalBounds().height/2.f});
}

void Selection::render(sf::RenderTarget& target){
    target.draw(this->background);
    target.draw(this->cursor);
    for (auto item : this->items)
        target.draw(item);
}

void Selection::moveCursorLeft(){
    this->curSelection = this->curSelection > 0 ? this->curSelection - 1 : this->curSelection;
}

void Selection::moveCursorRight(){
    this->curSelection = this->curSelection < static_cast<int>(this->items.size() - 1) ? this->curSelection + 1 : this->curSelection;
}
