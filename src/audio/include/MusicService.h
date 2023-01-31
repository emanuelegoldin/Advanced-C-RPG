#ifndef MUSICSERVICE_H
#define MUSICSERVICE_H

#include "Config.h"
#include "MusicTypeEnum.h"

#include <SFML/Audio.hpp>
#include <unordered_map>

class MusicService {
  private:
    sf::Music music;
    MusicType currentMusic;
    std::unordered_map<MusicType, std::string> musicPathMap;

    std::unordered_map<std::string, MusicType> musicTypeStringEnumMap = {
        { "MainMenu", MusicType::MainMenu },
        { "OpenWorld1", MusicType::OpenWorld1 },
        { "OpenWorld2", MusicType::OpenWorld2 },
        { "Combat1", MusicType::Combat1 },
        { "Combat2", MusicType::Combat2 }
    };

  public:
    MusicService(const std::filesystem::path& root_path, const config::Config& music_config);

    void playMusic();
    void playMusic(MusicType musicType);
    void pauseMusic();
    void stopMusic();
    void setVolume(float volume);
};

#endif
