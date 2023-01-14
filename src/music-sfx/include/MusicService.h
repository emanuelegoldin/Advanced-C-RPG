#ifndef MUSICSERVICE_H
#define MUSICSERVICE_H

#include "Config.h"

#include <SFML/Audio.hpp>

class MusicService {
  private:
    sf::Music currentMusic;
    std::unordered_map<uint32_t, std::string> musicPathMap;

  public:
    MusicService(const config::Config &initialValues);


};

#endif
