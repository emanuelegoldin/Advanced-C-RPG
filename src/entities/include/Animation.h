#pragma once

constexpr int SPRITE_WIDTH = 15;
constexpr int SPRITE_HEIGHT = 21;
constexpr int OFFSET_X = 16;
constexpr int OFFSET_Y = 48;

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "ConfigTable.h"

struct Frame {
    sf::IntRect rect;
    sf::Time duration;
};

class Animation {
  private:
    sf::Sprite& target;
    std::vector<Frame> frames = {};
    sf::Time length = sf::seconds(0.f);
    sf::Time totalProgress = sf::seconds(0.f);

    sf::Sound sfx;
    int sfxOffset = 0;
    int currentSfxOffset = 0;

  public:
    Animation(sf::Sprite& target);
    Animation(sf::Sprite& target, int sfxOffset);
    Animation(sf::Sprite& target, const config::ConfigTable& animation_frames);
    Animation(sf::Sprite& target, const config::ConfigTable& animation_frames, int sfxOffset);
    ~Animation();
    void addFrame(Frame&& frame);
    void addFrames(int numberOfSprites, int row, sf::Time frameDuration,
                   sf::Vector2i padding = sf::Vector2i(1, 1));
    void update(sf::Time elapsedTime,
                std::optional<std::reference_wrapper<sf::SoundBuffer>> soundBuffer = std::nullopt);
};