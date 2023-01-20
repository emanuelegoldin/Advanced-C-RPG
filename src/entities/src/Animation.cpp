#include "Animation.h"
#include <iostream>

Animation::~Animation() {}

Animation::Animation(sf::Sprite& target) : target(target) {}

Animation::Animation(sf::Sprite& target, const config::ConfigTable& animation_frames)
    : target(target) {
    std::array<int, 2> padding{ animation_frames.arrayValue<int, 2>({ "padding" }) };
    addFrames(animation_frames.value<int>({ "number_of_sprites" }),
              animation_frames.value<int>({ "row" }),
              sf::seconds(animation_frames.value<float>({ "frame_duration_seconds" })),
              sf::Vector2i(padding[0], padding[1]));
    sfxOffset = animation_frames.value<int>({ "sfxOffset" });
    currentSfxOffset = animation_frames.value<int>({ "sfxInitialOffset" });
    sfx.setVolume(animation_frames.value<float>({ "sfxVolume" }));
}

void Animation::addFrame(Frame&& frame) {
    frames.emplace_back(std::move(frame));
    length += frame.duration;
}

// padding(x,y) represent the space between two sprites
// on the x and y axis respectively.
// e.g. our player.png has 3 times the offset between two sprites
// on the x axe for idle and move animation.
void Animation::addFrames(int numberOfSprites, int row, sf::Time frameDuration,
                          sf::Vector2i padding) {
    for (int i = 0; i < numberOfSprites; i++) {
        addFrame(
            { sf::IntRect(i * padding.x * OFFSET_X, row * OFFSET_Y, SPRITE_WIDTH, SPRITE_HEIGHT),
              frameDuration });
    }
}

void Animation::update(sf::Time elapsedTime,
                       std::optional<std::reference_wrapper<sf::SoundBuffer>> soundBuffer) {
    totalProgress += elapsedTime;
    float progress = totalProgress.asSeconds();
    for (auto&& frame : frames) {
        progress -= frame.duration.asSeconds();

        if (progress <= 0.f) {
            if (target.getTextureRect() != frame.rect) {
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
            }

            return;
        }
    }

    // If progress remains positive --> we are at the last frame.
    // Reset the total progress after this iteration.
    target.setTextureRect(frames.back().rect);
    totalProgress = sf::Time::Zero;
}
