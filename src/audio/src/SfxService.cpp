#include "SfxService.h"
#include <iostream>

SfxService::SfxService(const std::filesystem::path& root_path, const config::Config& sfx_config) {
    const std::vector<config::ConfigTable> musicTable = sfx_config.arrayOfTables({ "sfx" });

    for (const auto& table : musicTable) {
        const std::string& sfxName = table.value<std::string>({ "name" });
        const std::string& sfxPath = (root_path / table.value<std::string>({ "path" })).string();
        sf::SoundBuffer buffer;
        if (buffer.loadFromFile(sfxPath)) {
            soundBuffers.insert({ sfxName, buffer });
        }
    }
}

std::optional<std::reference_wrapper<const sf::SoundBuffer>>
SfxService::getSfxBuffer(const std::string& sfxName) const {
    if (!soundBuffers.contains(sfxName)) {
        std::cerr << "Could not find sfx " << sfxName << std::endl;
        return std::nullopt;
    }

    const sf::SoundBuffer& pos = soundBuffers.find(sfxName)->second;
    return pos;

}

void SfxService::playBackgroundSfx() {
    if (backgroundSfx.getStatus() != sf::SoundSource::Playing) {
        backgroundSfx.play();
    }
}

void SfxService::playBackgroundSfx(const std::string& sfxName) {
    if (soundBuffers.contains(sfxName)) {
        if (backgroundSfx.getStatus() == sf::SoundSource::Playing) {
            backgroundSfx.stop();
        }

        backgroundSfx.setBuffer(soundBuffers.at(sfxName));
        backgroundSfx.setLoop(true);
        backgroundSfx.play();
    } else {
        std::cerr << "could not find sfx " << sfxName << std::endl;
    }
}

void SfxService::stopBackgroundSfx() {
    backgroundSfx.stop();
}
