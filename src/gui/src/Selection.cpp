#include "Selection.h"

Selection::Selection(std::vector<SelectionItem> items, sf::Vector2f dimensions, sf::Vector2f position, const Font& font)
    :   items(items),
        background(dimensions),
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
        sf::Text label = {};
        label.setFont(font.font());
        label.setCharacterSize(30);
        label.setFillColor(sf::Color::White);
        label.setOutlineColor(sf::Color::Black);
        label.setOutlineThickness(5);
        label.setString(item.getText());
        this->labels.push_back(label);
    }

    auto numberOfItems = this->items.size();
    auto offset = (this->background.getGlobalBounds().width / numberOfItems);
    auto padding = this->background.getGlobalBounds().width / 3.f;
    auto index = 0;
    for (auto &&label : this->labels){
        label.setPosition({origin.x + padding + offset * index - label.getGlobalBounds().width / 2.f,
             origin.y + this->background.getGlobalBounds().height / 2.f - label.getGlobalBounds().height / 2.f});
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
    for (auto label : this->labels)
        target.draw(label);
}

void Selection::moveCursorLeft(){
    this->curSelection = this->curSelection > 0 ? this->curSelection - 1 : this->curSelection;
}

void Selection::moveCursorRight(){
    this->curSelection = this->curSelection < static_cast<int>(this->items.size() - 1) ? this->curSelection + 1 : this->curSelection;
}

void Selection::onSelect(){
    this->items.at(this->curSelection).onSelect();
}