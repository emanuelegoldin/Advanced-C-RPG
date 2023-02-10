#include "LayerObject.h"

LayerObject::LayerObject(const rapidjson::Value& value)
    : objectClass{ value["class"].GetString() }, height{ value["height"].GetInt() },
      id{ value["id"].GetInt() }, name{ value["name"].GetString() },
      point{ value["point"].GetBool() }, rotation{ value["rotation"].GetInt() },
      visible{ value["visible"].GetBool() }, width{ value["width"].GetInt() },
      x{ value["x"].GetFloat() }, y{ value["y"].GetFloat() } {

    if (value.HasMember("properties") && !value["properties"].GetArray().Empty()) {
        for (auto &property : value["properties"].GetArray()) {
            auto &prop_key = property.GetObject()["name"];
            auto &prop_value = property.GetObject()["value"];
            if (prop_key == "specifier") {
                specifier = prop_value.GetInt();
            }
            if (prop_key == "quest") {
                quest_id = prop_value.GetInt();
            }
        }
    }
}

sf::FloatRect LayerObject::getBounds() const {
    return { x, y, static_cast<float>(width), static_cast<float>(height) };
}
