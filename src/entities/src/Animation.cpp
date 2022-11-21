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

void Animation::addFrames(int numberOfSprites, int row, sf::Time frameDuration, sf::Vector2i padding){
    for (int i = 0; i < numberOfSprites; i++){
        this->addFrame({
            sf::IntRect(
                i*padding.x*OFFSET_X,
                row*OFFSET_Y,
                SPRITE_WIDTH,
                SPRITE_HEIGHT
            ),
            frameDuration
        });
    }
}

void Animation::update(const float& elapsedTime){
    this->totalProgress += sf::seconds(elapsedTime);
    float progress = this->totalProgress.asSeconds();
    for(auto frame : this->frames) {
        progress -= frame.duration.asSeconds();  

        if (progress <= 0.f)
        {
           target.setTextureRect(frame.rect);  
           return;
        }
    }
    
    // If progress remains positive --> we are at the last frame.
    // Reset the total progress after this iteration.
    target.setTextureRect(frames.back().rect);
    this->totalProgress = sf::Time::Zero;
}

