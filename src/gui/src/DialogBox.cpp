#include "DialogBox.h"

DialogBox::DialogBox() : background_(), text_() {
    background_.setFillColor(sf::Color::White);
    background_.setOutlineColor(sf::Color::Black);
    background_.setOutlineThickness(5);

    text_.setFillColor(sf::Color::White);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(5);
}

DialogBox::DialogBox(sf::Vector2f size, sf::Vector2f position, const sf::Font& font,
                     const std::string& text)
    : background_(size) {
    background_.setPosition(position);
    background_.setFillColor(sf::Color::White);
    background_.setOutlineColor(sf::Color::Black);
    background_.setOutlineThickness(5);

    text_.setFont(font);
    text_.setString(text);
    text_.setCharacterSize(20);
    text_.setFillColor(sf::Color::White);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(5);
    text_.setPosition({ position.x + background_.getGlobalBounds().width / 10.f,
                        position.y + background_.getGlobalBounds().height / 5.f });
}
DialogBox::~DialogBox() {}

void DialogBox::update([[maybe_unused]] sf::Vector2f mousePosView,
                       [[maybe_unused]] sf::Vector2i mousePosWindow){};

void DialogBox::render(sf::RenderTarget& target) {
    target.draw(background_);
    target.draw(text_);
}

bool DialogBox::isActive() {
    return show_on_screen_;
};

void DialogBox::resetState() {}

void DialogBox::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
        show_on_screen_ = false;
    }
};

void DialogBox::setMessage(const std::string& msg) {
    text_.setString(msg);
};

void DialogBox::setShow() {
    show_on_screen_ = true;
}

void DialogBox::setPosition(const sf::Vector2f& position) {
    background_.setPosition(position);
    /* sf::Vector2f text_center = { text_.getGlobalBounds().width / 2.f,
                                 text_.getGlobalBounds().height / 2.f };
    text_.setOrigin(text_center); */
    text_.setPosition(sf::Vector2f{ background_.getSize().x * 0.1f, background_.getPosition().y });
}

void DialogBox::setFont(const sf::Font& font) {
    text_.setFont(font);
}

void DialogBox::setSize(const sf::Vector2f& size) {
    sf::Vector2f scaled_size = { size.x * 0.9f, size.y * 0.25f };
    background_.setSize(scaled_size);
    sf::Vector2f padding = { size.x * 0.05f, size.y * 0.75f };
    setPosition(padding);
}