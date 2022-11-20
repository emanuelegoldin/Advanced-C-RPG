#ifndef DIALOGSTATE_H
#define DIALOGSTATE_H

#include "DialogBox.h"
#include "State.h"

class DialogState : public State {
  private:
    DialogBox dialog;

  public:
    DialogState(const StateConfig& config, const std::string& text);
    virtual ~DialogState();

    void pause() override{};
    void resume() override{};
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
    void updateMousePositions(){};
};

#endif