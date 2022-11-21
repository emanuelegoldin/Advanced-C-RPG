#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

using enum CombatState::Status;

void CombatState::initBackgroundElements(){
    this->background.setFillColor(sf::Color(160,160,160));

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

CombatState::CombatState(sf::RenderWindow& window, Slime&& enemy)
    :   State(window),
        background(sf::Vector2f{window.getSize()}),
        enemy(std::move(enemy))
    {
        this->initBackgroundElements();
    }

CombatState::~CombatState(){}

void CombatState::update(const sf::Time& dTime){
    // Terminate the combat
    // TODO: move pop operation to Game.cpp
    if (this->battleStatus == EXIT_COMBAT){
        // Update player status, inventory, etc. here
        this->status = StateStatus::Finished;
        return;
    }

    // Create the menu when initialize.
    if (this->battleStatus == INIT){
        this->renderingVector.push_back(std::make_unique<CombatMenuState>(this->window, this->renderingVector, this->enemyHp, this->battleStatus));
        this->battleStatus = IDLE;
    }

    if (this->battleStatus == POP_BACK){
        this->renderingVector.pop_back();
        this->battleStatus = IDLE;
    }

    // Check if the battle is over.
    if (this->enemyHp <= 0){
        this->battleStatus = WIN;
        this->renderingVector.push_back(std::make_unique<DialogState>(
                    this->window,
                    "You defeated the enemy!",
                    [&battleStatus = this->battleStatus]() mutable {
                        battleStatus = EXIT_COMBAT;
                    }));
    }

    // Default: update background and element to render (if there are any).
    this->player.update(dTime);
    this->enemy.update(dTime);
    if (!this->renderingVector.empty())
        for (auto&& elem : this->renderingVector){
            elem->update(dTime);
        }
}
void CombatState::render(sf::RenderTarget& target){
    this->renderBackgroundElements(target);

    if(!this->renderingVector.empty()){
        for (auto&& elem : this->renderingVector){
            elem->render(target);
        }
    }
}
void CombatState::handleEvent(const sf::Event& event, const sf::Time& dTime){
    if(!this->renderingVector.empty()){
        this->renderingVector.back()->handleEvent(event, dTime);
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target){
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}

const Player& CombatState::getPlayer() const {
    return player;
}

