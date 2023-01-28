#include "MainMenuState.h"

#include "Button.h"
#include "GameState.h"
#include "SaveSelectionState.h"

MainMenuState::MainMenuState(const StateResources& resources) : MenuState(resources) {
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
    MenuState::pause();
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

void MainMenuState::render(sf::RenderTarget& target) {
    target.draw(backgroundColor);
    target.draw(backgroundImage);
    target.draw(title);
    MenuState::render(target);
}

void MainMenuState::handleEvent([[maybe_unused]] const sf::Event& event,
                                [[maybe_unused]] sf::Time dTime) {
    MenuState::handleEvent(event, dTime);
    handleButtonPress();
}

void MainMenuState::initButtons() {
    std::vector<std::reference_wrapper<const std::string>> button_ids{ start_button_id,
                                                                       continue_buttion_id,
                                                                       quit_button_id };
    std::vector<std::string> button_names{ "New Game", "Continue", "Quit" };
    const auto button_count = button_ids.size();

    auto& activeBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_pressed" }));
    auto& hoverBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_hover" }));
    auto& baseBtnTexture =
        loader().getTexture(stateConfig("main_menu").value<std::string>({ "button_unpressed" }));

    const sf::Font& font =
        loader().getFont(stateConfig("main_menu").value<std::string>({ "font" }));

    sf::Vector2f button_size{ title.getSize().x / 2.f, title.getSize().x / 6.f };
    auto vertical_offset = title.getPosition().y + title.getSize().y;
    float vertical_spacing =
        (window().getSize().y - vertical_offset - button_count * button_size.y) /
        (button_count + 1);
    float horizontal_indent = window().getSize().x / 2.0f - button_size.x / 2.0f;

    for (size_t i = 0; i < button_ids.size(); ++i) {
        const std::string& id = button_ids[i];
        const std::string& name = button_names[i];

        sf::Vector2f pos{ horizontal_indent, vertical_offset + vertical_spacing +
                                                 i * (button_size.y + vertical_spacing) };

        initComponent<Button>(id, pos, button_size, name, font, baseBtnColor, hoverBtnColor,
                              activeBtnColor, baseBtnTexture, hoverBtnTexture, activeBtnTexture);
    }
}

void MainMenuState::handleButtonPress() {
    auto& start_button = ui_components_[start_button_id];
    auto& quit_button = ui_components_[quit_button_id];
    auto& continue_button = ui_components_[continue_buttion_id];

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

    nextState = std::make_unique<SaveSelectionState>(resources, background, continue_save_,
                                                     SaveSelectionState::SelectionMode::Load);
    status = StateStatus::AddState;
}

void MainMenuState::startGameWithSave() {
    std::unique_ptr<GameState> game = std::make_unique<GameState>(resources);
    game->loadSave(continue_save_.value());
    continue_save_.reset();

    nextState = std::move(game);
    status = StateStatus::AddState;
}
