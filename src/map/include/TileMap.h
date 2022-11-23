#ifndef TILEMAP_H
#define TILEMAP_H

#include "SFML/Graphics.hpp"

#include "Map.h"
#include "TileSet.h"

#include <vector>

class TileMap : public sf::Drawable, public sf::Transformable {
  public:
    bool load(const TileSet& tileSet, const Layer& layer);

  private:
    sf::VertexArray vertices;
    sf::Texture texture;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif
