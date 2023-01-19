#include "Animation.h"
#include <iostream>

Animation::~Animation() {}

Animation::Animation(sf::Sprite& target) : target(target) {}

Animation::Animation(sf::Sprite& target, int sfxOffset) : Animation(target) {
    this->sfxOffset = sfxOffset;
    this->currentSfxOffset = sfxOffset;
}

Animation::Animation(sf::Sprite& target, const config::ConfigTable& animation_frames)
    : target(target) {
    std::array<int, 2> padding{ animation_frames.arrayValue<int, 2>({ "padding" }) };
    addFrames(animation_frames.value<int>({ "number_of_sprites" }),
              animation_frames.value<int>({ "row" }),
              sf::seconds(animation_frames.value<float>({ "frame_duration_seconds" })),
              sf::Vector2i(padding[0], padding[1]));
}

Animation::Animation(sf::Sprite& target, const config::ConfigTable& animation_frames, int sfxOffset)
    : Animation(target, animation_frames) {
    this->sfxOffset = sfxOffset;
    this->currentSfxOffset = sfxOffset;
}

void Animation::addFrame(Frame&& frame) {
    this->frames.emplace_back(std::move(frame));
    this->length += frame.duration;
}

// padding(x,y) represent the space between two sprites
// on the x and y axis respectively.
// e.g. our player.png has 3 times the offset between two sprites
// on the x axe for idle and move animation.
void Animation::addFrames(int numberOfSprites, int row, sf::Time frameDuration,
                          sf::Vector2i padding) {
    for (int i = 0; i < numberOfSprites; i++) {
        this->addFrame(
            { sf::IntRect(i * padding.x * OFFSET_X, row * OFFSET_Y, SPRITE_WIDTH, SPRITE_HEIGHT),
              frameDuration });
    }
}

void Animation::update(sf::Time elapsedTime,
                       std::optional<std::reference_wrapper<sf::SoundBuffer>> soundBuffer) {
    this->totalProgress += elapsedTime;
    float progress = this->totalProgress.asSeconds();
    for (auto&& frame : this->frames) {
        progress -= frame.duration.asSeconds();

        if (progress <= 0.f) {
            target.setTextureRect(frame.rect);

            if (soundBuffer.has_value()) {
                if (currentSfxOffset == 0) {
                    sfx.setBuffer(soundBuffer.value());
                    sfx.play();
                    currentSfxOffset = sfxOffset;
                } else {
                    currentSfxOffset--;
                }
            }

            return;
        }
    }

    // If progress remains positive --> we are at the last frame.
    // Reset the total progress after this iteration.
    target.setTextureRect(frames.back().rect);
    this->totalProgress = sf::Time::Zero;
}
