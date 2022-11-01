#include "Map.h"

Map::Map(std::string map) {

    rapidjson::Document mapDoc;
    mapDoc.Parse(map.c_str());

    height = mapDoc["height"].GetInt();
    infinite = mapDoc["infinite"].GetBool();

    rapidjson::Value::Array layersArray = mapDoc["layers"].GetArray();
    for (size_t i = 0; i < layersArray.Capacity(); ++i) {
        Layer layer(layersArray[i]);
        layers.push_back(layer);
    }

    std::reverse(layers.begin(), layers.end());

    nextlayerid = mapDoc["nextlayerid"].GetInt();
    nextobjectid = mapDoc["nextobjectid"].GetInt();
    orientation = mapDoc["orientation"].GetString();
    renderorder = mapDoc["renderorder"].GetString();
    tiledversion = mapDoc["tiledversion"].GetString();
    tileheight = mapDoc["tileheight"].GetInt();

    rapidjson::Value::Array tileSetArray = mapDoc["tilesets"].GetArray();
    for (size_t i = 0; i < tileSetArray.Capacity(); i++) {
        TileSetMap tileSet(tileSetArray[i]);
        tilesets.push_back(tileSet);
    }

    std::reverse(tilesets.begin(), tilesets.end());

    tilewidth = mapDoc["tilewidth"].GetInt();
    type = mapDoc["type"].GetString();
    version = atof(mapDoc["version"].GetString());
    width = mapDoc["width"].GetInt();
}

Map::~Map() {

}

void Map::render(sf::RenderTarget &target) {

}
