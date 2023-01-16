#include "CombatState.h"
#include "CombatMenuState.h"
#include "DialogState.h"

void CombatState::initBackgroundElements() {
    background.setFillColor(sf::Color::Cyan);

    enemy.scaleSprite({ -3.f, 3.f });
    enemy.setPosition(
        { background.getGlobalBounds().width * 0.85f, background.getGlobalBounds().height * 0.1f });

    player_starting_position_ = player.getSprite().getPosition();
    player.scaleSprite({ 5.f, 5.f });
    player.setPosition({ background.getGlobalBounds().width * 0.25f,
                         background.getGlobalBounds().height * 0.33f });
}

void CombatState::deinitBackgroundElements() {
    player.scaleSprite({ 1.0f / 5.0f, 1.0f / 5.0f });
    player.setPosition(player_starting_position_.x, player_starting_position_.y);
}

CombatState::CombatState(const StateConfig& config, const AudioServices& audioServices,
                         Player& player, Slime&& enemy)
    : State(config, audioServices), background(sf::Vector2f{ window().getSize() }), player(player),
      enemy(std::move(enemy)), combat_states{} {
    combat_states.emplace_back(
        std::make_unique<CombatMenuState>(state_config, audioServices, player, enemy));
    initBackgroundElements();
    audioServices.musicService.setCurrentMusic(MusicType::Combat1);
}

CombatState::~CombatState() {}

void CombatState::update(sf::Time dTime) {
    // Default: update background and element to render (if there are any).
    for (auto& elem : combat_states) {
        elem->update(dTime);
    }

    player.update(dTime);
    enemy.update(dTime);
}

void CombatState::render(sf::RenderTarget& target) {
    renderBackgroundElements(target);

    for (auto& elem : combat_states) {
        elem->render(target);
    }
}
void CombatState::handleEvent(const sf::Event& event, sf::Time dTime) {
    auto& top_state = combat_states.back();
    top_state->handleEvent(event, dTime);

    StateStatus top_state_status = top_state->getStatus();

    if (top_state_status == StateStatus::Finished) {
        combat_states.pop_back();

        if (combat_states.empty()) {
            status = StateStatus::Finished;

            // reset player
            deinitBackgroundElements();
            audioServices.musicService.setCurrentMusic(MusicType::OpenWorld1);
        }
    } else if (top_state_status == StateStatus::AddState) {
        combat_states.emplace_back(top_state->getNextState());
    }
}

void CombatState::renderBackgroundElements(sf::RenderTarget& target) {
    target.draw(background);
    enemy.render(target);
    player.render(target);
}

void CombatState::pause() {
    status = StateStatus::Paused;
}

void CombatState::resume() {
    status = StateStatus::Running;
}
