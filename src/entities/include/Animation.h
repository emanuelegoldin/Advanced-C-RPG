#ifndef ANIMATION_H
#define ANIMATION_H

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

struct Frame{
    sf::IntRect rect;
    sf::Time duration;
};

class Animation{
    private:
        sf::Sprite& target;
        std::vector<Frame> frames = {};
        sf::Time length = sf::seconds(0.f);
        sf::Time totalProgress = sf::seconds(0.f);
    public:
        Animation(sf::Sprite& target);
        ~Animation();
        void addFrame(Frame&& frame);
        void update(const float& elapsedTime);
};

#endif