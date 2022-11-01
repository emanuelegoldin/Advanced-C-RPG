#include "TileSet.h"


TileSet::TileSet(int firstgid, std::string tileset) {
    this->firstgid = firstgid;
    rapidjson::Document tileSetDoc;
    tileSetDoc.Parse(tileset.c_str());

    columns = tileSetDoc["columns"].GetInt();
    image = tileSetDoc["image"].GetString();
    imageHeight = tileSetDoc["imageheight"].GetInt();
    imageWidth = tileSetDoc["imagewidth"].GetInt();
    margin = tileSetDoc["margin"].GetInt();
    name = tileSetDoc["name"].GetString();
    spacing = tileSetDoc["spacing"].GetInt();
    tilecount = tileSetDoc["tilecount"].GetInt();
    tiledversion = tileSetDoc["tiledversion"].GetString();
    tileheight = tileSetDoc["tileheight"].GetInt();
    tilewidth = tileSetDoc["tilewidth"].GetInt();
    type = tileSetDoc["type"].GetString();
    version = atof(tileSetDoc["version"].GetString());
}

TileSet::~TileSet() {

}
