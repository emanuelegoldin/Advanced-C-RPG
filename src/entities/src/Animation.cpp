#include "Animation.h"
#include <iostream>
Animation::Animation(sf::Sprite& target)
    :   target(target)
    {}

Animation::~Animation(){}

void Animation::addFrame(Frame&& frame){
    this->frames.emplace_back(std::move(frame));
    this->length += frame.duration;
}

void Animation::update(const float& elapsedTime){
    this->totalProgress += sf::seconds(elapsedTime);
    float progress = this->totalProgress.asSeconds();
    for(auto frame : this->frames) {
        progress -= frame.duration.asSeconds();  

        if (progress <= 0.f || &frame == &frames.back())
        {
           target.setTextureRect(frame.rect);  
           return;
        }
    }
    target.setTextureRect(frames.back().rect);
    this->totalProgress = sf::Time::Zero;
}

