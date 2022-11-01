#ifndef RPG_TILESET_H
#define RPG_TILESET_H

#include "rapidjson/document.h"

#include <string>

class TileSet {
private:
    int firstgid;
    int columns;
    std::string image;
    int imageHeight;
    int imageWidth;
    int margin;
    std::string name;
    int spacing;
    int tilecount;
    std::string tiledversion;
    int tileheight;
    int tilewidth;
    std::string type;
    float version;

public:
    TileSet() {}
    TileSet(int firstgid, std::string tileset);
    ~TileSet();

    int getFirstGid() { return firstgid; }
    int getColumns() { return columns; }
    std::string getImage() { return image; }
    int getImageHeight() { return imageHeight; }
    int getImageWidth() { return imageWidth; }
    int getMargin() { return margin; }
    std::string getName() { return name; }
    int getSpacing() { return spacing; }
    int getTileCount(){ return tilecount; }
    std::string getTiledVersion() { return tiledversion; }
    int getTileHeight() { return tileheight; }
    int getTileWidth() { return tilewidth; }
    std::string getType() { return type; }

};
#endif
