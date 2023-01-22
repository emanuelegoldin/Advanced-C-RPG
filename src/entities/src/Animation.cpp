#include "Animation.h"
#include <iostream>

Animation::Animation(sf::Sprite& target) : target(target) {}

Animation::Animation(sf::Sprite& target, const config::ConfigTable& animation_frames)
    : target(target), offset{ animation_frames.value<int>({ "offset_x" }),
                              animation_frames.value<int>({ "offset_y" }) },
      sprite_area{ animation_frames.value<int>({ "sprite_width" }),
                   animation_frames.value<int>({ "sprite_height" }) },
      between_sprite_{ animation_frames.value<int>({ "between_sprite" }) } {
    addFrames(animation_frames.value<int>({ "number_of_sprites" }),
              sf::seconds(animation_frames.value<float>({ "frame_duration_seconds" })));
    sfxOffset = animation_frames.value<int>({ "sfxOffset" });
    currentSfxOffset = animation_frames.value<int>({ "sfxInitialOffset" });
    sfx.setVolume(animation_frames.value<float>({ "sfxVolume" }));
}

Animation::Animation(sf::Sprite& target, std::optional<const config::ConfigTable> optional_table)
    : Animation(target) {
    if (optional_table.has_value()) {
        auto animation_config = optional_table.value().begin().table().value();
        offset = { animation_config.value<int>({ "offset_x" }),
                   animation_config.value<int>({ "offset_y" }) };
        sprite_area = { animation_config.value<int>({ "sprite_width" }),
                        animation_config.value<int>({ "sprite_height" }) };
        between_sprite_ = animation_config.value<int>({ "between_sprite" });
        addFrames(animation_config.value<int>({ "number_of_sprites" }),
                  sf::seconds(animation_config.value<float>({ "frame_duration_seconds" })));
    }
}

Animation::~Animation() {}

void Animation::addFrame(Frame&& frame) {
    frames.emplace_back(std::move(frame));
    length += frame.duration;
}

void Animation::addFrames(int numberOfSprites, sf::Time frameDuration) {
    for (int i = 0; i < numberOfSprites; i++) {
        addFrame({ sf::IntRect(offset.x + i * (between_sprite_ + sprite_area.x), offset.y,
                               sprite_area.x, sprite_area.y),
                   frameDuration });
    }
}

// TODO: remove updateOnce; move logic into update.
std::pair<bool, bool> Animation::update(sf::Time elapsedTime) {
    auto p = updateOnce(elapsedTime);
    if (p.first)
        resetProgress();
    return p;
}

std::pair<bool, bool> Animation::updateOnce(sf::Time elapsedTime) {
    bool sound = false;
    bool animation_finished = false;
    totalProgress += elapsedTime;
    float progress = this->totalProgress.asSeconds();
    for (auto& frame : frames) {
        progress -= frame.duration.asSeconds();

        if (progress <= 0.f) {
            if (target.getTextureRect() != frame.rect) {
                target.setTextureRect(frame.rect);

                if (currentSfxOffset == 0) {
                    currentSfxOffset = sfxOffset;
                    sound = true;
                } else {
                    currentSfxOffset--;
                }
                return std::pair<bool, bool>({ animation_finished, sound });
            }
        }
    }
    resetProgress();
    animation_finished = true;
    return std::pair<bool, bool>({ animation_finished, sound });
}

void Animation::resetProgress() {
    target.setTextureRect(frames.back().rect);
    totalProgress = sf::Time::Zero;
}