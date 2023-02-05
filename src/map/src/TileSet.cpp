#include "TileSet.h"

TileSet::TileSet(int firstGid, const std::string& tileSetJson) {
    this->firstGid = firstGid;
    rapidjson::Document tileSetDoc;
    tileSetDoc.Parse(tileSetJson.c_str());

    columns = tileSetDoc["columns"].GetInt();
    image = tileSetDoc["image"].GetString();
    imageHeight = tileSetDoc["imageheight"].GetInt();
    imageWidth = tileSetDoc["imagewidth"].GetInt();
    margin = tileSetDoc["margin"].GetInt();
    name = tileSetDoc["name"].GetString();
    spacing = tileSetDoc["spacing"].GetInt();
    tileCount = tileSetDoc["tilecount"].GetInt();
    tiledVersion = tileSetDoc["tiledversion"].GetString();
    tileHeight = tileSetDoc["tileheight"].GetInt();
    tileWidth = tileSetDoc["tilewidth"].GetInt();
    type = tileSetDoc["type"].GetString();
    version = float(atof(tileSetDoc["version"].GetString()));
}
