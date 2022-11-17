#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

void CombatState::initBackgroundElements() {
    this->background.setFillColor(sf::Color::Cyan);

    this->enemy.scaleSprite({ -3.f, 3.f });
    this->enemy.setSpritePosition({ this->background.getGlobalBounds().width * 0.85f,
                                    this->background.getGlobalBounds().height * 0.1f });
    this->player.scaleSprite({ 5.f, 5.f });
    this->player.setSpritePosition({ this->background.getGlobalBounds().width * 0.25f,
                                     this->background.getGlobalBounds().height * 0.33f });
}

CombatState::CombatState(sf::RenderWindow& window, const config::GameConfig& config, Player& player,
                         Slime&& enemy)
    : State(window, config), background(sf::Vector2f{ window.getSize() }), player(player),
      enemy(std::move(enemy)) {
    this->initBackgroundElements();
}

CombatState::~CombatState() {}

void CombatState::update(const float& dTime) {
    // Create the menu when initialize.
    if (initial_loop_) {
        renderingVector.push_back(std::make_unique<CombatMenuState>(this->window, config));
        initial_loop_ = false;
    }

    // Default: update background and element to render (if there are any).
    for (auto& elem : renderingVector) {
        elem->update(dTime);
    }

    player.update(dTime);
    enemy.update(dTime);
}

void CombatState::render(sf::RenderTarget& target) {
    renderBackgroundElements(target);

    for (auto& elem : renderingVector) {
        elem->render(target);
    }
}
void CombatState::handleEvent(const sf::Event& event, const float& dTime) {
    if (!renderingVector.empty()) {
        if (renderingVector.size() == 1) {
            std::unique_ptr<CombatMenuState>& menu =
                reinterpret_cast<std::unique_ptr<CombatMenuState>&>(renderingVector.back());
            menu->handleEvent(event, dTime);
            performAction(menu->getAction());
        } else {
            this->renderingVector.back()->handleEvent(event, dTime);
            updateRenderingVector();
        }
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}

void CombatState::updateRenderingVector() {
    auto& last_state = renderingVector.back();

    switch (last_state->status()) {
        case StateStatus::PUSH: renderingVector.push_back(last_state->nextState()); break;
        case StateStatus::POP: renderingVector.pop_back(); break;
        case StateStatus::POP_AND_PUSH: {
            std::unique_ptr<State> next_state = last_state->nextState();
            renderingVector.pop_back();
            renderingVector.push_back(std::move(next_state));
            break;
        }
        case StateStatus::RUNNING:
        default: break;
    }
}

void CombatState::performAction(Action action) {
    if (action == Action::FIGHT) {
        if (--enemyHp <= 0) {
            renderingVector.emplace_back(
                std::make_unique<DialogState>(window, config, "You defeated the enemy!"));
            combat_finished_ = true;
        } else {
            renderingVector.emplace_back(std::make_unique<DialogState>(
                window, config, "The enemy still has " + std::to_string(enemyHp) + " hp"));
        }
    } else if (action == Action::RUN) {
        renderingVector.emplace_back(
            std::make_unique<DialogState>(window, config, "You f****** coward..."));
        combat_finished_ = true;
    }
}

StateStatus CombatState::status() const {
    // combat_finished_ means we displayed the last dialog box for the combat
    // renderingVector.size() == 1 means that only the combat menu is on the stack
    // => The user clicked away the last dialog box, therefore we can leave the combat
    return (combat_finished_ && renderingVector.size() == 1) ? StateStatus::POP
                                                             : StateStatus::RUNNING;
}

std::unique_ptr<State> CombatState::nextState() const {
    return std::unique_ptr<State>();
}
