#include "DialogBox.h"

DialogBox::DialogBox(const config::Config& initialValues)
    : background_(), text_(), scale_size_{ initialValues.value<sf::Vector2f>({ "scale", "size" }) },
      scale_padding_{ initialValues.value<sf::Vector2f>({ "scale", "padding" }) },
      scale_position_{ initialValues.value<sf::Vector2f>({ "scale", "position" }) },
      outline_thickness_{ initialValues.value<float>({ "configuration", "outline" }) },
      character_size_{ initialValues.value<uint>({ "configuration", "character_size" }) },
      letter_spacing_{ initialValues.value<float>({ "configuration", "letter_spacing" }) },
      line_spacing_{ initialValues.value<float>({ "configuration", "line_spacing" }) } {
    int background_outline = initialValues.valueOrDefault<uint32_t>(
        { "configuration", "background_outline" }, outline_thickness_);
    background_.setFillColor(sf::Color::White);
    background_.setOutlineColor(sf::Color::Black);
    background_.setOutlineThickness(background_outline);

    sf::Color fill_color =
        initialValues.valueOrDefault<sf::Color>({ "configuration", "color" }, sf::Color::White);
    text_.setFillColor(fill_color);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(outline_thickness_);
    text_.setCharacterSize(character_size_);
    text_.setLetterSpacing(letter_spacing_);
    text_.setLineSpacing(line_spacing_);
}

DialogBox::~DialogBox() {}

void DialogBox::update([[maybe_unused]] sf::Vector2f mousePosView,
                       [[maybe_unused]] sf::Vector2i mousePosWindow){};

void DialogBox::render(sf::RenderTarget& target) {
    target.draw(background_);
    target.draw(text_);
}

bool DialogBox::isActive() const {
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
    text_.setPosition(sf::Vector2f{ background_.getSize().x * 0.1f + background_.getPosition().x,
                                    background_.getPosition().y });
}

void DialogBox::scaleToText() {
    sf::FloatRect extent = text_.getLocalBounds();
    float text_indent = 0.1f;

    sf::Vector2f old_background_size = background_.getSize();

    sf::Vector2f text_size{ (extent.width + extent.left), (extent.height + extent.top) };
    float scaling_factor = (1.0f - 2 * text_indent);
    background_.setSize({ text_size.x / scaling_factor, text_size.y / scaling_factor });

    sf::Vector2f position{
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
    background_.setSize(size);
}

void DialogBox::scaleByVector(sf::Vector2f scaleVector, sf::Vector2f newPosition) {
    background_.setScale(scaleVector);
    background_.move(newPosition);
    text_.move(newPosition);
}

float DialogBox::getWidth() const {
    return background_.getGlobalBounds().width;
}
float DialogBox::getHeight() const {
    return background_.getGlobalBounds().height;
}