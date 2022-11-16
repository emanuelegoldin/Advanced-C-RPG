#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

using enum CombatState::Status;

void CombatState::initBackgroundElements() {
    this->background.setFillColor(sf::Color::Cyan);

    this->enemy.scaleSprite({ -3.f, 3.f });
    this->enemy.setSpritePosition({ this->background.getGlobalBounds().width * 0.85f,
                                    this->background.getGlobalBounds().height * 0.1f });
    this->player.scaleSprite({ 5.f, 5.f });
    this->player.setSpritePosition({ this->background.getGlobalBounds().width * 0.25f,
                                     this->background.getGlobalBounds().height * 0.33f });
}

CombatState::CombatState(sf::RenderWindow& window, statesStackRef statesStack,
                         const config::GameConfig& config, Player& player, Slime&& enemy)
    : State(window, statesStack, config), background(sf::Vector2f{ window.getSize() }),
      player(player), enemy(std::move(enemy)) {
    this->initBackgroundElements();
}

CombatState::~CombatState() {}

void CombatState::update(const float& dTime) {
    // Terminate the combat
    // TODO: move pop operation to Game.cpp
    if (this->status == EXIT_COMBAT) {
        // Update player status, inventory, etc. here
        this->statesStack.pop();
        return;
    }

    // Create the menu when initialize.
    if (this->status == INIT) {
        this->renderingVector.push_back(
            std::make_unique<CombatMenuState>(this->window, this->statesStack, config,
                                              this->renderingVector, this->enemyHp, this->status));
        this->status = IDLE;
    }

    if (this->status == POP_BACK) {
        this->renderingVector.pop_back();
        this->status = IDLE;
    }

    // Check if the battle is over.
    if (this->enemyHp <= 0) {
        this->status = WIN;
        this->renderingVector.push_back(std::make_unique<DialogState>(
            this->window, this->statesStack, config, "You defeated the enemy!",
            [&status = this->status]() mutable { status = EXIT_COMBAT; }));
    }

    // Default: update background and element to render (if there are any).
    this->player.update(dTime);
    this->enemy.update(dTime);
    if (!this->renderingVector.empty())
        for (auto&& elem : this->renderingVector) {
            elem->update(dTime);
        }
}
void CombatState::render(sf::RenderTarget& target) {
    this->renderBackgroundElements(target);

    if (!this->renderingVector.empty()) {
        for (auto&& elem : this->renderingVector) {
            elem->render(target);
        }
    }
}
void CombatState::handleEvent(const sf::Event& event, const float& dTime) {
    if (!this->renderingVector.empty()) {
        this->renderingVector.back()->handleEvent(event, dTime);
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}
