#include "ResourceLoader.h"

#include <exception>

ResourceLoader::ResourceLoader(const std::filesystem::path& root_path) : root_path_(root_path) {}

const sf::Texture& ResourceLoader::getTexture(const std::string& texture_path,
                                              const sf::IntRect& area) {
    if (textures_.find(texture_path) == textures_.end()) {
        std::filesystem::path source_path = root_path_ / texture_path;
        sf::Texture texture;
        if (texture.loadFromFile(source_path.string(), area)) {
            textures_[source_path] = std::move(texture);
        } else {
            // TODO/FIXME: Use default texture instead
            throw std::invalid_argument("Failed to load texture from '" + texture_path + "'");
        }
    }

    return textures_[texture_path];
}

const sf::Font& ResourceLoader::getFont(const std::string& font_path) {
    if (fonts_.find(font_path) == fonts_.end()) {
        std::filesystem::path source_path = root_path_ / font_path;
        sf::Font font;
        if (font.loadFromFile(source_path.string())) {
            fonts_[font_path] = std::move(font);
        } else {
            // TODO/FIXME: Use default font instead
            throw std::invalid_argument("Unable to load font from '" + font_path + "'");
        }
    }

    return fonts_[font_path];
}

const sf::Font& ResourceLoader::getFont(const config::Config& config,
                                        const config::Config::ConfigPath& key) {
    std::string font_path = config.value<std::string>(key);
    return getFont(font_path);
}
