#ifndef SFXSERVICE_H
#define SFXSERVICE_H

#include "Config.h"

#include <SFML/Audio.hpp>

class SfxService {
  private:
    sf::Sound currentSfx;
    sf::Sound backgroundSfx;
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;

  public:
    SfxService(const config::Config& sfx_config);

    void playSfx(const std::string& sfxName);
    void playBackgroundSfx(const std::string& sfxName);

};

#endif
