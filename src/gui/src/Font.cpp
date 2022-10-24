#include "Font.h"

#include <stdexcept>

#include "ResourcePath.h"

Font::Font(const std::filesystem::path& path)
{
    const ResourcePath font_path(path);
    if (!this->font_.loadFromFile(font_path.path().string()))
	{
		throw std::invalid_argument("Unable to load font from '" +
                                    font_path.path().string() + "'");
	}
}

sf::Font& Font::font() {
    return font_;
}

const sf::Font& Font::font() const {
    return font_;
}
