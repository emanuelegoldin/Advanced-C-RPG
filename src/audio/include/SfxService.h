#ifndef SFXSERVICE_H
#define SFXSERVICE_H

#include "Config.h"

#include <SFML/Audio.hpp>
#include <unordered_map>

class SfxService {
  private:
    sf::Sound backgroundSfx;
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;

  public:
    SfxService(const std::filesystem::path& root_path, const config::Config& sfx_config);

    std::optional<std::reference_wrapper<const sf::SoundBuffer>>
    getSfxBuffer(const std::string& sfxName) const;
    void playBackgroundSfx();
    void playBackgroundSfx(const std::string& sfxName);
    void stopBackgroundSfx();
};

#endif
