#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "ConfigTable.h"

struct Frame {
    sf::IntRect rect;
    sf::Time duration;
};

struct AnimationResult {
    bool isAnimationTerminated;
    bool reproduceSound;
};

class Animation {
  private:
    sf::Sprite& target;
    std::vector<Frame> frames = {};
    sf::Time length = sf::seconds(0.f);
    sf::Time totalProgress = sf::seconds(0.f);
    sf::Vector2i offset = { 0, 0 };
    sf::Vector2i sprite_area = { 0, 0 };
    int between_sprite_ = 0;

    void resetProgress();

    sf::Sound sfx;
    int sfxOffset = 0;
    int currentSfxOffset = 0;

  public:
    Animation(sf::Sprite& target);
    Animation(sf::Sprite& target, const config::ConfigTable& animation_frames);
    Animation(sf::Sprite& target, std::optional<const config::ConfigTable> optional_table);
    ~Animation();
    void addFrame(Frame&& frame);
    void addFrames(int numberOfSprites, sf::Time frameDuration);
    AnimationResult update(sf::Time elapsedTime);
};