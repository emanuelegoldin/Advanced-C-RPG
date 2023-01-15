#include "Animation.h"
#include <iostream>

Animation::Animation(sf::Sprite& target) : target(target) {}

Animation::Animation(sf::Sprite& target, const config::ConfigTable& animation_frames)
    : target(target), offset{ animation_frames.value<int>({ "offset_x" }),
                              animation_frames.value<int>({ "offset_y" }) },
      sprite_area{ animation_frames.value<int>({ "sprite_width" }),
                   animation_frames.value<int>({ "sprite_height" }) } {
    addFrames(animation_frames.value<int>({ "number_of_sprites" }),
              animation_frames.value<int>({ "row" }),
              sf::seconds(animation_frames.value<float>({ "frame_duration_seconds" })));
}

Animation::~Animation() {}

void Animation::addFrame(Frame&& frame) {
    this->frames.emplace_back(std::move(frame));
    this->length += frame.duration;
}

// padding(x,y) represent the space between two sprites
// on the x and y axis respectively.
// e.g. our player.png has 3 times the offset between two sprites
// on the x axe for idle and move animation.
void Animation::addFrames(int numberOfSprites, int row, sf::Time frameDuration) {
    for (int i = 0; i < numberOfSprites; i++) {
        this->addFrame(
            { sf::IntRect(i * (offset.x + sprite_area.x), row * (offset.y + sprite_area.y),
                          sprite_area.x, sprite_area.y),
              frameDuration });
    }
}

void Animation::update(sf::Time elapsedTime) {
    totalProgress += elapsedTime;
    float progress = totalProgress.asSeconds();
    for (auto&& frame : this->frames) {
        progress -= frame.duration.asSeconds();

        if (progress <= 0.f) {
            target.setTextureRect(frame.rect);
            return;
        }
    }

    resetProgress();
}

void Animation::updateOnce(sf::Time elapsedTime) {
    this->totalProgress += elapsedTime;
    float progress = this->totalProgress.asSeconds();
    for (auto&& frame : this->frames) {
        progress -= frame.duration.asSeconds();

        if (progress <= 0.f) {
            target.setTextureRect(frame.rect);
            return;
        }
    }
}

void Animation::resetProgress() {
    target.setTextureRect(frames.back().rect);
    totalProgress = sf::Time::Zero;
}