#include "DialogState.h"

DialogState::DialogState(sf::RenderWindow& window, const std::string& text, std::function<void()> callback)
    :   State(window),
        font(DIALOG_FONT),
        dialog({
            text,
            {window.getSize().x * 0.9f, window.getSize().y * 0.25f},
            {window.getSize().x * 0.05f,window.getSize().y * 0.75f},
            this->font
        }),
        callback(callback)
    {}

DialogState::~DialogState(){}

void DialogState::update([[maybe_unused]]const sf::Time& dTime){}

void DialogState::render(sf::RenderTarget &target){
    this->dialog.render(target);
}

void DialogState::handleEvent(const sf::Event& event, [[maybe_unused]]const sf::Time& dTime){
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter){
        std::invoke(this->callback);
    }
}