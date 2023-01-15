#pragma once

constexpr int SPRITE_WIDTH = 15;
constexpr int SPRITE_HEIGHT = 21;
constexpr int OFFSET_X = 16;
constexpr int OFFSET_Y = 48;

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
    sf::Vector2i offset = { 0, 0 };
    sf::Vector2i sprite_area = { 0, 0 };

    void resetProgress();

  public:
    Animation(sf::Sprite& target);
    Animation(sf::Sprite& target, const config::ConfigTable& animation_frames);
    ~Animation();
    void addFrame(Frame&& frame);
    void addFrames(int numberOfSprites, int row, sf::Time frameDuration);
    void update(sf::Time elapsedTime);
    void updateOnce(sf::Time elapsedTime);
};