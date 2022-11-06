#include "CombatState.h"
#include "CombatMenuState.h"

using enum CombatState::Status;

CombatState::CombatState(sf::RenderWindow& window, statesVectorRef statesVector)
    :   State(window, statesVector),
        background(sf::Vector2f{window.getSize()})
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
    (void)dTime;
    if (this->status == Status::INIT){
        this->statesVector.emplace_back(std::make_unique<CombatMenuState>(this->window, this->statesVector));
        this->status = Status::SELECT_ACTION;
    }
}
void CombatState::render(sf::RenderTarget& target){
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}
void CombatState::handleEvent(const sf::Event& event, const float& dTime){
    (void)event;
    (void)dTime;
}

