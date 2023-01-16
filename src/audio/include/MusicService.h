#ifndef MUSICSERVICE_H
#define MUSICSERVICE_H

#include "Config.h"
#include "MusicTypeEnum.h"

#include <SFML/Audio.hpp>

class MusicService {
  private:
    sf::Music currentMusic;
    std::unordered_map<MusicType, std::string> musicPathMap;

    std::unordered_map<std::string, MusicType> musicTypeStringEnumMap = {
        { "MainMenu", MusicType::MainMenu },
        { "OpenWorld1", MusicType::OpenWorld1 },
        { "OpenWorld2", MusicType::OpenWorld2 },
        { "Combat1", MusicType::Combat1 },
        { "Combat2", MusicType::Combat2 }
    };

    void loadMusic(const config::Config& music_config);

  public:
    MusicService(const config::Config& music_config);

    void startMusic();
    void stopMusic();
    void setCurrentMusic(MusicType musicType);
    void setVolume(float volume);
};

#endif
