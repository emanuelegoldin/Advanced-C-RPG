#pragma once

#include "State.h"
#include "UiComponent.h"

class MenuState : public State {
  protected:
    std::unordered_map<std::string, std::unique_ptr<UiComponent>> ui_components_;

    template <class Component, typename... Args>
    void initComponent(const std::string& id, Args&... args) {
        ui_components_[id] = std::make_unique<Component>(args...);
    }

  public:
    MenuState(const StateResources& resources);
    virtual void pause() override;
    virtual void resume() override;
    virtual void update(sf::Time dTime) override;
    virtual void render(sf::RenderTarget& target) override;
    virtual void handleEvent(const sf::Event& event, sf::Time dTime) override = 0;
};