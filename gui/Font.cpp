#include "Font.h"

#include <stdexcept>

Font::Font(const std::filesystem::path& path)
{
    if (!this->font_.loadFromFile(path.string()))
	{
		throw std::invalid_argument("Unable to load font from '" + path.string() + "'");
	}
}

sf::Font& Font::font() {
    return font_;
}

const sf::Font& Font::font() const {
    return font_;
}
