#ifndef DIALOGSTATE_H
#define DIALOGSTATE_H

#include "DialogBox.h"
#include "Font.h"
#include "State.h"

class DialogState : public State {
  private:
    Font font;
    DialogBox dialog;
    std::function<void()> callback;

  public:
    DialogState(sf::RenderWindow& window, statesStackRef statesStack,
                const config::GameConfig& config, const std::string& text,
                std::function<void()> callback);
    virtual ~DialogState();

    void pause(){};
    void resume(){};
    void update(const float& dTime);
    void render(sf::RenderTarget& target);
    void handleEvent(const sf::Event& event, const float& dTime);
    void updateMousePositions(){};
};

#endif