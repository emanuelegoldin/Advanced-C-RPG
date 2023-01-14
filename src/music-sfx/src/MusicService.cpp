#include "../include/MusicService.h"
#include <iostream>

MusicService::MusicService(const config::Config& initialValues) {
    const std::vector<config::ConfigTable> musicTable = initialValues.arrayOfTables({ "music" });

    for (const auto& table : musicTable) {
        const std::string& typeString = table.value<std::string>({ "type" });
        musicPathMap.insert(
            { musicTypeStringEnumMap.at(typeString), table.value<std::string>({ "path" }) });
    }

    if (!(currentMusic.openFromFile(musicPathMap.at(MusicType::MainMenu)))) {
        std::cerr << "Could not load music: " << musicPathMap.at(MusicType::MainMenu) << std::endl;
    } else {
        currentMusic.setLoop(true);
        currentMusic.setVolume(20.0f);
        currentMusic.play();
    }
}

void MusicService::setCurrentMusic(MusicType musicType) {
    std::cout << " - " << std::endl;
//    for ([[maybe_unused]]const auto& entry : musicTypeEnumStringMap) {
//        std::cout << entry.second << std::endl;
//    }
//    std::cout << " - " << musicTypeEnumStringMap.at(musicType) << std::endl;
    currentMusic.stop();
    std::basic_string<char>& filename = musicPathMap.at(musicType);
    std::cout << " - " << filename << std::endl;
    currentMusic.openFromFile(filename);
    currentMusic.play();
}

void MusicService::setVolume(float volume) {
    currentMusic.setVolume(volume);
}
