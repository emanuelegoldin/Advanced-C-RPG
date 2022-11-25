#ifndef TILEMAP_H
#define TILEMAP_H

#include "SFML/Graphics.hpp"

#include "TileSet.h"
#include "Map.h"

#include <vector>

class TileMap : public sf::Drawable, public sf::Transformable {
private:
    sf::VertexArray vertices;
    sf::Texture texture;
    sf::Vector2u worldGridSize;
    sf::Vector2u viewGridSize;

    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

public:
    explicit TileMap(sf::Vector2u worldGridSize, sf::Vector2u viewGridSize);

    bool load(const TileSet &tileSet, const Layer &layer);
    void render(sf::RenderTarget &target, sf::Vector2i viewGridPosition) const;

};

#endif
