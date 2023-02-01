#include "InteractDialog.h"

InteractDialog::InteractDialog(const sf::Vector2f& windowSize, const config::Config& initialValues,
                               const ResourceLoader& loader) : UiComponent(),
                               window_size(windowSize),
                               font(loader.getFont(initialValues.value<std::string>({ "configuration", "font" }))),
                               keyboard_button_texture(loader.getTexture(initialValues.value<std::string>({ "configuration", "texture" }))),
                               default_description(initialValues.value<std::string>({ "descriptions", "default" })),
                               margin(initialValues.value<sf::Vector2f>({ "configuration", "margin" })){
    keyboard_button.setSize(initialValues.value<sf::Vector2f>({ "configuration", "button_size" }));
    keyboard_button.setTexture(&keyboard_button_texture);
    keyboard_button.setTextureRect(initialValues.value<sf::IntRect>({ "configuration", "texture_area" }));
    description.setFont(font);
    description.setCharacterSize(
            initialValues.value<uint32_t>({ "configuration", "character_size" })
            );
    description.setLetterSpacing(
            initialValues.value<float>({ "configuration", "letter_spacing" })
            );
    description.setLineSpacing(
            initialValues.value<float>({ "configuration", "line_spacing" })
            );
    description.setOutlineThickness(
            initialValues.value<float>({ "configuration", "outline" })
            );
    std::cout << default_description << std::endl;
    description.setString(default_description);
    alignAtBottomRight();
}

void InteractDialog::update([[maybe_unused]] sf::Vector2f mousePosView, [[maybe_unused]] sf::Vector2i mousePosWindow) {
}

void InteractDialog::render([[maybe_unused]] sf::RenderTarget &target) {
    state = InteractDialogState::Shown;
    target.draw(description);
    target.draw(keyboard_button);
}

bool InteractDialog::isActive() const {
    return state == InteractDialogState::Shown;
}

void InteractDialog::show() {
    state = InteractDialogState::Shown;
}

void InteractDialog::resetState() {
    state = InteractDialogState::Hidden;
    description.setString(default_description);
}

void InteractDialog::setDescription(const std::string& newDescription) {
    description.setString(newDescription);
}

void InteractDialog::alignAtBottomRight() {
    description.setPosition(window_size.x - (description.getLocalBounds().width + margin.x), window_size.y - (description.getLocalBounds().height + margin.y));
    description.setOrigin(description.getGlobalBounds().width / 2, description.getGlobalBounds().height);
    keyboard_button.setPosition(description.getGlobalBounds().left - (keyboard_button.getSize().x + margin.x),
                                description.getGlobalBounds().top + description.getLocalBounds().height / 2 - keyboard_button.getLocalBounds().height / 2);
}

InteractDialog::~InteractDialog() = default;
