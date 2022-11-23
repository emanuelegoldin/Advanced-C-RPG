#include "ResourceLoader.h"

#include <exception>

ResourceLoader::ResourceLoader(const std::filesystem::path& root_path) : root_path_(root_path) {}

const sf::Texture& ResourceLoader::getTexture(const std::string& texture_path,
                                              const sf::IntRect& area) const {
    if (textures_.find(texture_path) == textures_.end()) {
        std::filesystem::path source_path = root_path_ / texture_path;
        textures_[texture_path] = std::make_unique<sf::Texture>();
        sf::Texture& texture = *textures_[texture_path];
        if (!texture.loadFromFile(source_path.string(), area)) {
            // TODO/FIXME: Use default texture instead
            throw std::invalid_argument("Failed to load texture from '" + source_path.string() +
                                        "'");
        }
    }

    return *textures_[texture_path];
}

const sf::Font& ResourceLoader::getFont(const std::string& font_path) const {
    if (fonts_.find(font_path) == fonts_.end()) {
        std::filesystem::path source_path = root_path_ / font_path;
        fonts_[font_path] = std::make_unique<sf::Font>();
        sf::Font& font = *fonts_[font_path];
        if (!font.loadFromFile(source_path.string())) {
            // TODO/FIXME: Use default font instead
            throw std::invalid_argument("Unable to load font from '" + font_path + "'");
        }
    }

    return *fonts_[font_path];
}

const sf::Font& ResourceLoader::getFont(const config::Config& config,
                                        const config::ConfigPath& key) const {
    std::string font_path = config.value<std::string>(key);
    return getFont(font_path);
}
