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

//    std::unordered_map<MusicType, std::string> musicTypeEnumStringMap = {
//        { MusicType::MainMenu, "MainMenu" },
//        { MusicType::OpenWorld1, "OpenWorld1" },
//        { MusicType::OpenWorld2, "OpenWorld2" },
//        { MusicType::Combat1, "Combat1" },
//        { MusicType::Combat2, "Combat2" }
//    };

  public:
    MusicService(const config::Config& initialValues);

    void setCurrentMusic(MusicType musicType);
    void setVolume(float volume);
};

#endif
