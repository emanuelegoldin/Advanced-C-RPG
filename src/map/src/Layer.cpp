#include "../include/Layer.h"

Layer::Layer(const rapidjson::Value& value) {
    id = value["id"].GetInt();
    type = value["type"].GetString();
    if (type == "tilelayer") {
        for (auto& a : value["data"].GetArray()) {
            data.push_back(a.GetInt());
        }
        height = value["height"].GetInt();
        width = value["width"].GetInt();
    } else if (type == "imagelayer") {
        image = value["image"].GetString();
    } else {
        throw std::invalid_argument("The type of layer " + std::to_string(id) + " is invalid");
    }

    name = value["name"].GetString();
    opacity = value["opacity"].GetInt();
    visible = value["visible"].GetBool();
    x = value["x"].GetInt();
    y = value["y"].GetInt();
}
