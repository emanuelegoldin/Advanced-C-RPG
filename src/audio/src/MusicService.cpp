#include "MusicService.h"

MusicService::MusicService(const std::filesystem::path& root_path,
                           const config::Config& music_config) {
    const std::vector<config::ConfigTable> musicTable = music_config.arrayOfTables({ "music" });

    for (const auto& table : musicTable) {
        const std::string& typeString = table.value<std::string>({ "type" });
        const std::string& path = (root_path / table.value<std::string>({ "path" })).string();
        musicPathMap.insert({ musicTypeStringEnumMap.at(typeString), path });
    }

    music.setLoop(true);
    music.setVolume(10.0f);
}

void MusicService::playMusic() {
    if (music.getStatus() != sf::SoundSource::Playing) {
        music.play();
    }
}

void MusicService::playMusic(MusicType musicType) {
    stopMusic();

    if (musicPathMap.contains(musicType)) {
        music.openFromFile(musicPathMap.at(musicType));
        music.play();
    }
}

void MusicService::pauseMusic() {
    if (music.getStatus() == sf::SoundSource::Playing) {
        music.pause();
    }
}

void MusicService::stopMusic() {
    if (music.getStatus() == sf::SoundSource::Playing) {
        music.stop();
    }
}

void MusicService::setVolume(float volume) {
    if (music.getDuration() != sf::Time::Zero) {
        music.setVolume(volume);
    }
}
