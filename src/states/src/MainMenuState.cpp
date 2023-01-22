#include "MainMenuState.h"

#include "Button.h"
#include "GameState.h"
#include "SaveSelectionState.h"

MainMenuState::MainMenuState(const StateResources& resources)
    : State(resources) {
    window().setKeyRepeatEnabled(false);
    backgroundImage.setTexture(
        &loader().getTexture(stateConfig("main_menu").value<std::string>({ "background" })));
    auto windowSize = sf::Vector2f(window().getSize());
    auto backgroundImageSize = sf::Vector2f(backgroundImage.getTexture()->getSize());
    backgroundColor.setFillColor(background_color);
    backgroundColor.setSize(windowSize);
    if (windowSize.x > windowSize.y) {
        backgroundImage.setSize(sf::Vector2f(windowSize.x, backgroundImageSize.y * windowSize.x /
                                                               backgroundImageSize.x));
        backgroundImage.setPosition(0, -(backgroundImage.getSize().y - windowSize.y));
    } else {
        backgroundImage.setSize(sf::Vector2f(
            backgroundImageSize.x * windowSize.y / backgroundImageSize.y, windowSize.y));
    }
    title.setTexture(
        &loader().getTexture(stateConfig("main_menu").value<std::string>({ "title" })));
    auto titleImageSize = sf::Vector2f(title.getTexture()->getSize());
    auto titleHeight = titleImageSize.y * (windowSize.x / titleImageSize.x);
    title.setSize(sf::Vector2f(windowSize.x, titleHeight) * .6f);
    title.setPosition((windowSize.x / 2) - title.getSize().x / 2, windowSize.y / 4);
    initButtons();

    resources.musicService.playMusic(MusicType::MainMenu);
}

MainMenuState::~MainMenuState() = default;

void MainMenuState::pause() {
    status = StateStatus::Paused;
    std::cout << "MainMenuState paused!" << std::endl;
}

void MainMenuState::resume() {
    status = StateStatus::Running;
    resources.musicService.playMusic(MusicType::MainMenu);
    resources.sfxService.stopBackgroundSfx();
    std::cout << "MainMenuState resumed!" << std::endl;

    if (isSaveSelected()) {
        startGameWithSave();
    }
}

void MainMenuState::update([[maybe_unused]] sf::Time dTime) {
    updateMousePositions(std::nullopt);
    handleButtonPress();
}

void MainMenuState::render(sf::RenderTarget& target) {
    target.draw(backgroundColor);
    target.draw(backgroundImage);
    target.draw(title);
    for (auto& ui_component : ui_components) {
        ui_component.second->renderSelfAndChildren(target);
    }
}

void MainMenuState::handleEvent([[maybe_unused]] const sf::Event& event,
                                [[maybe_unused]] sf::Time dTime) {
    updateButtonStates();
    for (auto& child : ui_components) {
        child.second->handleEvent(event);
    }
}

void MainMenuState::initButtons() {
    auto baseBtnColor = sf::Color::White;
    auto hoverBtnColor = sf::Color::White;
    auto activeBtnColor = sf::Color::White;
    auto& activeBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_pressed" }));
    auto& hoverBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_hover" }));
    auto& baseBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_unpressed" }));

    const sf::Font& font =
        loader().getFont(stateConfig("main_menu").value<std::string>({ "font" }));

    auto firstButtonPosition = title.getPosition() + title.getSize() / 2.f;
    auto buttonWidth = title.getSize().x / 2;
    auto buttonHeight = buttonWidth / 3.f;
    firstButtonPosition.x -= buttonWidth / 2;
    firstButtonPosition.y += title.getSize().y + static_cast<float>(buttonHeight);

    ui_components[start_button_id] = std::make_unique<Button>(
        sf::Vector2f(firstButtonPosition), sf::Vector2f(floor(buttonWidth), floor(buttonHeight)),
        "New Game", font, baseBtnColor, hoverBtnColor, activeBtnColor, baseBtnTexture,
        hoverBtnTexture, activeBtnTexture);
    ui_components[continue_buttion_id] = std::make_unique<Button>(
        sf::Vector2f(firstButtonPosition.x, firstButtonPosition.y + buttonHeight + 10),
        sf::Vector2f(floor(buttonWidth), floor(buttonHeight)), "Continue", font, baseBtnColor,
        hoverBtnColor, activeBtnColor, baseBtnTexture, hoverBtnTexture, activeBtnTexture);
    ui_components[quit_button_id] = std::make_unique<Button>(
        sf::Vector2f(firstButtonPosition.x, firstButtonPosition.y + 2 * buttonHeight + 20),
        sf::Vector2f(floor(buttonWidth), floor(buttonHeight)), "Quit", font, baseBtnColor,
        hoverBtnColor, activeBtnColor, baseBtnTexture, hoverBtnTexture, activeBtnTexture);
}

void MainMenuState::updateButtonStates() {
    for (auto& ui_component : ui_components) {
        ui_component.second->update(mousePosView, mousePosWindow);
    }
}

void MainMenuState::handleButtonPress() {
    auto& start_button = ui_components[start_button_id];
    auto& quit_button = ui_components[quit_button_id];
    auto& continue_button = ui_components[continue_buttion_id];

    if (start_button != nullptr && start_button->isActive()) {
        nextState = std::make_unique<GameState>(resources);
        status = StateStatus::AddState;
        start_button->resetState();
    } else if (quit_button != nullptr && quit_button->isActive()) {
        this->status = StateStatus::Finished;
    } else if (continue_button != nullptr && continue_button->isActive()) {
        showSaveSelection();
        continue_button->resetState();
    }
}

bool MainMenuState::isSaveSelected() const {
    return continue_save_.has_value();
}

void MainMenuState::showSaveSelection() {
    // create background texture
    sf::RenderTexture render_texture;
    render_texture.create(window().getSize().x, window().getSize().y);
    render_texture.draw(backgroundColor);
    render_texture.draw(backgroundImage);
    render_texture.display();

    SaveSelectionBackground background{ .texture = render_texture.getTexture(),
                                        .fill_color = sf::Color::White };

    nextState = std::make_unique<SaveSelectionState>(state_config, background, continue_save_,
                                                     SaveSelectionState::SelectionMode::Load);
    status = StateStatus::AddState;
}

void MainMenuState::startGameWithSave() {
    std::unique_ptr<GameState> game = std::make_unique<GameState>(state_config);
    game->loadSave(continue_save_.value());
    continue_save_.reset();

    nextState = std::move(game);
    status = StateStatus::AddState;
}
