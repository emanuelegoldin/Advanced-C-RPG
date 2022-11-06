#include "DialogState.h"

DialogState::DialogState(sf::RenderWindow& window, statesVectorRef statesVector, std::string text, std::function<void()> callback)
    :   State(window, statesVector),
        font(DIALOG_FONT),
        dialog({
            text,
            {static_cast<float>(window.getSize().x), window.getSize().y * 0.1f},
            {0.f, window.getSize().y * 0.9f},
            this->font
        }),
        callback(callback)
    {}

DialogState::~DialogState(){}

void DialogState::update(const float& dTime){
    (void)dTime;
}

void DialogState::render(sf::RenderTarget &target){
    this->dialog.render(target);
}

void DialogState::handleEvent(const sf::Event& event, const float& dTime){
    (void)dTime;
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter){
        std::invoke(this->callback);
    }
}