#include "CombatState.h"
#include "CombatMenuState.h"

using enum CombatState::Status;

void CombatState::initBackgroundElements(){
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

CombatState::CombatState(sf::RenderWindow& window, statesStackRef statesStack)
    :   State(window, statesStack),
        background(sf::Vector2f{window.getSize()})
    {
        this->initBackgroundElements();
    }

CombatState::~CombatState(){}

void CombatState::update(const float& dTime){
    (void)dTime;
    if (this->status == Status::INIT){
        this->renderingVector.push_back(std::make_unique<CombatMenuState>(this->window, this->statesStack, this->renderingVector));
        this->status = Status::SELECT_ACTION;
    }
}
void CombatState::render(sf::RenderTarget& target){
    this->renderBackgroundElements(target);

    // Render other states if they exist (e.g. combat menu, dialog)
    if(!this->renderingVector.empty()){
        for (auto&& elem : this->renderingVector){
            elem->render(target);
        }
    }
}
void CombatState::handleEvent(const sf::Event& event, const float& dTime){
    if(!this->renderingVector.empty()){
        this->renderingVector.back()->handleEvent(event, dTime);
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target){
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}

