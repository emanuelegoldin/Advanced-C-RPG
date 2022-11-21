#ifndef DIALOGSTATE_H
#define DIALOGSTATE_H

#include "State.h"
#include "DialogBox.h"
#include "Font.h"

class DialogState : 
    public State
{
    private:
        Font font;
        DialogBox dialog;
        std::function<void()> callback;
    public:
        DialogState(sf::RenderWindow& window, const std::string& text, std::function<void()> callback);
        virtual ~DialogState();

        void pause(){};
	    void resume(){};
	    void update(const sf::Time& dTime);
	    void render(sf::RenderTarget& target);
	    void handleEvent(const sf::Event& event, const sf::Time& dTime);

        static inline constexpr const char* DIALOG_FONT = "fonts/alagard.ttf";
};

#endif