#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

void CombatState::initBackgroundElements() {
    this->background.setFillColor(sf::Color::Cyan);

    this->enemy.scaleSprite({ -3.f, 3.f });
    this->enemy.setSpritePosition({ this->background.getGlobalBounds().width * 0.85f,
                                    this->background.getGlobalBounds().height * 0.1f });

    player_starting_position_ = player.getSprite().getPosition();
    this->player.scaleSprite({ 5.f, 5.f });
    this->player.setSpritePosition({ this->background.getGlobalBounds().width * 0.25f,
                                     this->background.getGlobalBounds().height * 0.33f });
}

void CombatState::deinitBackgroundElements() {
    player.scaleSprite({ 1.0f / 5.0f, 1.0f / 5.0f });
    player.setPosition(player_starting_position_.x, player_starting_position_.y);
}

CombatState::CombatState(const StateConfig& config, Player& player, Slime&& enemy)
    : State(config), background(sf::Vector2f{ window().getSize() }), player(player),
      enemy(std::move(enemy)), renderingVector{} {
    renderingVector.emplace_back(
        std::move(std::make_unique<CombatMenuState>(state_config, player, this->enemy)));
    this->initBackgroundElements();
}

CombatState::~CombatState() {}

void CombatState::update(const float& dTime) {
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
    auto& top_state = renderingVector.back();
    top_state->handleEvent(event, dTime);

    StateStatus top_state_status = top_state->getStatus();

    if (top_state_status == StateStatus::Finished) {
        renderingVector.pop_back();

        if (renderingVector.empty()) {
            status = StateStatus::Finished;

            // reset player
            deinitBackgroundElements();
        }
    } else if (top_state_status == StateStatus::AddState) {
        renderingVector.emplace_back(top_state->getNextState());
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(this->background);
    this->enemy.render(target);
    this->player.render(target);
}

void CombatState::pause() {
    status = StateStatus::Paused;
}

void CombatState::resume() {
    status = StateStatus::Running;
}
