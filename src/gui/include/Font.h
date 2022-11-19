#ifndef FONT_H
#define FONT_H

#include <filesystem>
#include <functional>

#include <SFML/Graphics.hpp>

class Font {
  public:
    explicit Font(const std::filesystem::path& path);

    sf::Font& font();
    const sf::Font& font() const;

  private:
    sf::Font font_;
};

#endif
