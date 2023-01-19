#include "../include/MusicService.h"
#include <iostream>

MusicService::MusicService(const std::filesystem::path& root_path,
                           const config::Config& music_config) {
    const std::vector<config::ConfigTable> musicTable = music_config.arrayOfTables({ "music" });

    for (const auto& table : musicTable) {
        const std::string& typeString = table.value<std::string>({ "type" });
        const std::string& path = root_path / table.value<std::string>({ "path" });
        musicPathMap.insert(
            { musicTypeStringEnumMap.at(typeString), path });
    }

    if (!(currentMusic.openFromFile(musicPathMap.at(MusicType::MainMenu)))) {
        std::cerr << "Could not load audio: " << musicPathMap.at(MusicType::MainMenu) << std::endl;
    } else {
        currentMusic.setLoop(true);
        currentMusic.setVolume(10.0f);
        currentMusic.play();
    }
}

void MusicService::startMusic() {
    if (currentMusic.getStatus() != sf::SoundSource::Playing) {
        currentMusic.play();
    }
}

void MusicService::stopMusic() {
    if (currentMusic.getStatus() == sf::SoundSource::Playing) {
        currentMusic.stop();
    }
}

void MusicService::setCurrentMusic(MusicType musicType) {
    stopMusic();

    if (musicPathMap.contains(musicType)) {
        currentMusic.openFromFile(musicPathMap.at(musicType));
        currentMusic.play();
    }
}

void MusicService::setVolume(float volume) {
    if (currentMusic.getDuration() != sf::Time::Zero) {
        currentMusic.setVolume(volume);
    }
}
