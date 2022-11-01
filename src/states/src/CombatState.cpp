#include "CombatState.h"

CombatState::CombatState(sf::RenderWindow& window, std::stack<std::unique_ptr<State>>& stateStack)
    :   State(window, stateStack),
        background(sf::Vector2f{window.getSize()}),
        combatMenu(window, stateStack)
    {
        this->background.setFillColor(sf::Color::Cyan);

        this->enemy.scaleSprite({-3.f,3.f});
        this->enemy.setSpritePosition({
            this->background.getGlobalBounds().width * 0.85f,
            this->background.getGlobalBounds().height * 0.1f
        });

        this->player.scaleSprite({5.f,5.f});
        this->player.setSpritePosition({
            this->background.getGlobalBounds().width * 0.25f,
            this->background.getGlobalBounds().height * 0.33f
        });
    }

CombatState::~CombatState(){}

void CombatState::update(const float& dTime){
    this->combatMenu.update(dTime);
}
void CombatState::render(sf::RenderTarget& target){
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
    this->combatMenu.render(target);
}
void CombatState::handleEvent(const sf::Event& event, const float& dTime){
    this->combatMenu.handleEvent(event, dTime);
}
