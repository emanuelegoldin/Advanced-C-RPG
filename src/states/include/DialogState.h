#ifndef DIALOGSTATE_H
#define DIALOGSTATE_H

#include "DialogBox.h"
#include "Font.h"
#include "State.h"

class DialogState : public State {
  private:
    Font font;
    DialogBox dialog;

    bool should_exit_;

  public:
    DialogState(sf::RenderWindow& window, const config::GameConfig& config,
                const std::string& text);
    virtual ~DialogState();

    void pause() override{};
    void resume() override{};
    void update(const float& dTime) override;
    void render(sf::RenderTarget& target) override;
    void handleEvent(const sf::Event& event, const float& dTime) override;
    void updateMousePositions(){};

    StateStatus status() const override;
    std::unique_ptr<State> nextState() const override;
};

#endif