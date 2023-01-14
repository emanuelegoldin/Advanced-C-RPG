#include "../include/MusicService.h"

MusicService::MusicService(const config::Config& initialValues) {
    const std::vector<config::ConfigTable> musicTable = initialValues.arrayOfTables({ "music" });

    for (const auto& music : musicTable) {
        musicPathMap.insert(
            { music.value<uint32_t>({ "id" }), music.value<std::string>({ "path" }) });
    }

    currentMusic.openFromFile(musicPathMap.at(0));
    currentMusic.play();
}
