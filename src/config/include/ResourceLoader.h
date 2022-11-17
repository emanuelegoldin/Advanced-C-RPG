#pragma once

#include <filesystem>
#include <unordered_map>

#include <SFML/Graphics.hpp>

#include "Config.h"

class ResourceLoader {
  public:
    explicit ResourceLoader(const std::filesystem::path& root_path);

    const sf::Texture& getTexture(const std::string& texture_path,
                                  const sf::IntRect& area = sf::IntRect());
    const sf::Font& getFont(const std::string& font_path);

    const sf::Font& getFont(const config::Config& config, const config::Config::ConfigPath& key);

  private:
    const std::filesystem::path root_path_;
    std::unordered_map<std::string, sf::Texture> textures_;
    std::unordered_map<std::string, sf::Font> fonts_;
};
