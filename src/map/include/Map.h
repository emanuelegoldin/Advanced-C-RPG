#ifndef MAP_H
#define MAP_H

#include "Layer.h"
#include "TileSetMap.h"

#include "rapidjson/document.h"

#include <string>
#include <vector>

// SFML includes
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

class Map {
  private:
    int height;
    bool infinite;
    std::vector<Layer> layers;
    int nextlayerid;
    int nextobjectid;
    std::string orientation;
    std::string renderorder;
    std::string tiledversion;
    int tileheight;
    std::vector<TileSetMap> tilesets;
    int tilewidth;
    std::string type;
    float version;
    int width;

  public:
    Map(const std::string& mapContent);

    // Getters
    int getHeight() { return height; }
    bool isInfinite() { return infinite; }
    const std::vector<Layer>& getLayers() { return layers; }
    int getNextLayerId() { return nextlayerid; }
    int getNextObjectId() { return nextobjectid; }
    const std::string& getOrientation() { return orientation; }
    const std::string& getRenderOrder() { return renderorder; }
    const std::string& getTiledVersion() { return tiledversion; }
    int getTileHeight() { return tileheight; }
    const std::vector<TileSetMap>& getTileSetMap() { return tilesets; }
    int getTileWidth() { return tilewidth; }
    const std::string& getType() { return type; }
    float getVersion() { return version; }
    int getWidth() { return width; }

    // Functions
    void render();
};

#endif
