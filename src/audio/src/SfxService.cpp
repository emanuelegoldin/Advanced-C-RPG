#include "SfxService.h"
#include <iostream>

SfxService::SfxService(const config::Config& sfx_config) {
    const std::vector<config::ConfigTable> musicTable = sfx_config.arrayOfTables({ "sfx" });

    for (const auto& table : musicTable) {
        const std::string& sfxName = table.value<std::string>({ "name" });
        const std::string& sfxPath = table.value<std::string>({ "path" });
        sf::SoundBuffer buffer;
        if (buffer.loadFromFile(sfxPath)) {
            soundBuffers.insert({ sfxName, buffer });
        }
    }
}

void SfxService::playSfx(const std::string& sfxName) {
    if (soundBuffers.contains(sfxName)) {
        if (currentSfx.getStatus() == sf::SoundSource::Playing) {
            currentSfx.stop();
        }

        currentSfx.setBuffer(soundBuffers.at(sfxName));
        currentSfx.play();
    } else {
        std::cerr << "could not find sfx " << sfxName << std::endl;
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
