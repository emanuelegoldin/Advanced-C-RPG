#include "LayerObject.h"

LayerObject::LayerObject(const rapidjson::Value& value)
    : objectClass{ value["class"].GetString() }, height{ value["height"].GetInt() },
      id{ value["id"].GetInt() }, name{ value["name"].GetString() },
      point{ value["point"].GetBool() }, rotation{ value["rotation"].GetInt() },
      visible{ value["visible"].GetBool() }, width{ value["width"].GetInt() },
      x{ value["x"].GetFloat() }, y{ value["y"].GetFloat() } {

    if (objectClass == "item") {
        itemId = value["properties"].GetArray()[0]["value"].GetInt();
    }
}

sf::FloatRect LayerObject::getBounds() const {
    return { x, y, static_cast<float>(width), static_cast<float>(height) };
}
