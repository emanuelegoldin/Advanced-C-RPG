#include "DialogBox.h"

DialogBox::DialogBox(const sf::Vector2f& windowSize, const sf::Font& font,
                     const config::Config& initialValues)
    : background_(), text_(), scale_size_{ initialValues.value<sf::Vector2f>({ "scale", "size" }) },
      scale_padding_{ initialValues.value<sf::Vector2f>({ "scale", "padding" }) },
      scale_position_{ initialValues.value<sf::Vector2f>({ "scale", "position" }) },
      outline_thickness_{ initialValues.value<float>({ "configuration", "outline" }) },
      character_size_{ initialValues.value<uint32_t>({ "configuration", "character_size" }) },
      letter_spacing_{ initialValues.value<float>({ "configuration", "letter_spacing" }) },
      line_spacing_{ initialValues.value<float>({ "configuration", "line_spacing" }) } {
    float background_outline = initialValues.valueOrDefault<float>(
        { "configuration", "background_outline" }, outline_thickness_);
    background_.setFillColor(initialValues.valueOrDefault<sf::Color>({ "configuration", "background_color" }, sf::Color::White));
    background_.setOutlineColor(initialValues.valueOrDefault<sf::Color>({ "configuration", "outline_color" }, sf::Color::Black));
    background_.setOutlineThickness(background_outline);
    setSize(windowSize);

    sf::Color fill_color =
        initialValues.valueOrDefault<sf::Color>({ "configuration", "color" }, sf::Color::White);
    text_.setFillColor(fill_color);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(outline_thickness_);
    text_.setCharacterSize(character_size_);
    text_.setLetterSpacing(letter_spacing_);
    text_.setLineSpacing(line_spacing_);
    text_.setFont(font);
    text_.setString(initialValues.valueOrDefault<std::string>({ "text" }, ""));

    heading_ = sf::Text(text_);
    heading_.setCharacterSize(
            initialValues.valueOrDefault<uint>({ "configuration", "heading_character_size" }, text_.getCharacterSize())
            );
    heading_.setOutlineColor(
            initialValues.valueOrDefault<sf::Color>({ "configuration", "heading_color" }, sf::Color::Black)
            );

    setRelativePosition(windowSize);
}

DialogBox::~DialogBox() {}

void DialogBox::update([[maybe_unused]] sf::Vector2f mousePosView,
                       [[maybe_unused]] sf::Vector2i mousePosWindow){};

void DialogBox::render(sf::RenderTarget& target) {
    target.draw(background_);
    target.draw(text_);
    target.draw(heading_);
}

bool DialogBox::isActive() const {
    return show_on_screen_;
};

void DialogBox::resetState() {
    show_on_screen_ = false;
}

void DialogBox::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E) {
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
    text_.setPosition(
        sf::Vector2f{ background_.getSize().x * scale_padding_.x + background_.getPosition().x,
                      background_.getSize().y * scale_padding_.y + background_.getPosition().y });
}

void DialogBox::scaleToText() {
    const sf::FloatRect extent = text_.getLocalBounds();
    const sf::Vector2f scaling_factor{ 1.0f - 2 * scale_padding_.x,
                                       1.0f - 2 * 1.5f * scale_padding_.y };

    const sf::Vector2f old_background_size = background_.getSize();
    const sf::Vector2f text_size{ (extent.width + extent.left), (extent.height + extent.top) };
    background_.setSize({ text_size.x / scaling_factor.x, text_size.y / scaling_factor.y });

    const sf::Vector2f position{
        background_.getPosition().x + (old_background_size.x - background_.getSize().x),
        background_.getPosition().y + (old_background_size.y - background_.getSize().y)
    };
    setPosition(position);
}

void DialogBox::moveText(const sf::Vector2f& move) {
    text_.move(move);
}

void DialogBox::setTexture(const sf::Texture& texture) {
    background_.setTexture(&texture);
}

void DialogBox::setFont(const sf::Font& font) {
    text_.setFont(font);
}

void DialogBox::setSize(const sf::Vector2f& size) {
    background_.setSize({ size.x * scale_size_.x, size.y * scale_size_.y });
}

void DialogBox::setRelativePosition(const sf::Vector2f& renderWindowSize) {
    background_.setPosition(
        { renderWindowSize.x * scale_position_.x, renderWindowSize.y * scale_position_.y });
    text_.setPosition(
        sf::Vector2f{ background_.getSize().x * scale_padding_.x + background_.getPosition().x,
                      background_.getSize().y * scale_padding_.y + background_.getPosition().y });
    heading_.setPosition(
            sf::Vector2f{ background_.getPosition().x + background_.getSize().x / 15,
                          background_.getPosition().y - heading_.getCharacterSize() });
}

void DialogBox::setHeadingText(const std::string& heading) {
    heading_.setString(heading);
}

float DialogBox::getWidth() const {
    return background_.getGlobalBounds().width;
}
float DialogBox::getHeight() const {
    return background_.getGlobalBounds().height;
}