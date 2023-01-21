#pragma once

#include <cstdint>

#include "UiComponent.h"

template <class UiComponentType> class TimedUi : public UiComponent {
  public:
    TimedUi(UiComponentType&& component, sf::Time display_duration);

    void update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) override;
    void render(sf::RenderTarget& target) override;
    bool isActive() const override;
    void resetState() override;

    void handleEvent(const sf::Event& event) override;

    void hide();
    void show();

    bool isVisible() const;
    void restartTimer();

    UiComponentType& content();
    const UiComponentType& content() const;

  private:
    UiComponentType component_;
    bool hidden_;
    sf::Time display_duration_;
    sf::Clock clock_;
};

template <typename T>
TimedUi<T>::TimedUi(T&& component, sf::Time display_duration)
    : component_{ std::move(component) }, hidden_{ true },
      display_duration_{ display_duration }, clock_{} {}

template <typename T>
void TimedUi<T>::update(sf::Vector2f mousePosView, sf::Vector2i mousePosWindow) {
    if (isVisible()) {
        component_.update(mousePosView, mousePosWindow);
    }
}

template <typename T> void TimedUi<T>::render(sf::RenderTarget& target) {
    if (isVisible()) {
        component_.renderSelfAndChildren(target);
    }
}

template <typename T> bool TimedUi<T>::isActive() const {
    return isVisible() && component_.isActive();
}

template <typename T> void TimedUi<T>::resetState() {
    restartTimer();
    component_.resetState();
}

template <typename T> void TimedUi<T>::handleEvent(const sf::Event& event) {
    if (isVisible()) {
        component_.handleEvent(event);
    }
}

template <typename T> void TimedUi<T>::hide() {
    hidden_ = true;
}

template <typename T> void TimedUi<T>::show() {
    hidden_ = false;
}

template <typename T> bool TimedUi<T>::isVisible() const {
    sf::Time elapsed_time = clock_.getElapsedTime();
    return !hidden_ && elapsed_time < display_duration_;
}

template <typename T> void TimedUi<T>::restartTimer() {
    show();
    clock_.restart();
}

template <typename T> T& TimedUi<T>::content() {
    return component_;
}

template <typename T> const T& TimedUi<T>::content() const {
    return component_;
}
