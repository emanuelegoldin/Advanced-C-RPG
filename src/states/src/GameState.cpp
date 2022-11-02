#include "GameState.h"
#include "ResourcePath.h"

GameState::GameState(sf::RenderWindow &window)
        : State(window) {
    window.setKeyRepeatEnabled(false);
    this->player.setPosition(32.f, 64.f);
    initMap();
}

void GameState::initMap() {
    // Parse map from map file
    const ResourcePath mapPath("assets/maps/TestMap.json");
    std::string mapStr = readFile(mapPath.path().string());
    Map map(mapStr);

    // Parse tileSets from map
    tileSetMaps = map.getTileSetMap();
    for (auto & tileSetMap : tileSetMaps) {
        const ResourcePath tileSetMapPath("assets/tilesets/" + tileSetMap.getSource());
        TileSet tileSet(tileSetMap.getFirstGId(), readFile(tileSetMapPath.path().string()));
        tileSets.push_back(tileSet);
    }

    // Get tiles/background from map
    layers = map.getLayers();
    for (auto & layer : layers) {
        if (layer.getType() == "tilelayer") {
            tileMapRender.emplace_back();
            tileMapRender.back().load(findTileSet(layer), layer);
        }
        else if(layer.getType() == "imagelayer"){
            background.loadFromFile(layer.getImage());
        }
    }
}

std::string GameState::readFile(const std::string& filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

TileSet GameState::findTileSet(Layer& layer) {
    for (auto d : layer.getData()) {
        if (d != 0) {
            for (auto& t : tileSets) {
                if (d >= t.getFirstGid()) {
                    return t;
                }
            }
        }
    }
    return {};
}

GameState::~GameState()
{
}

void GameState::pause()
{
	this->isPaused = true;
	std::cout << "GameState paused!" << std::endl;
}

void GameState::resume()
{
	this->isPaused = false;
	std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(const float& dTime)
{
	this->updateMousePositions();
	this->player.update(dTime);
}

void GameState::render(sf::RenderTarget& target)
{
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        target.draw(tileMapRender[i - 1]);
    }
	this->player.render(target);
}

void GameState::handleEvent(const sf::Event& event, const float& dTime)
{
	(void)dTime;
	if (event.type == sf::Event::KeyPressed)
	{
		if (event.key.code == sf::Keyboard::Escape)
		{
			if (!this->isPaused) {
				this->pause();
			} else {
				this->resume();
			}
		}
		else if (event.key.code == sf::Keyboard::A)
		{
			this->player.moveLeft = true;
		}
		else if (event.key.code == sf::Keyboard::D)
		{
			this->player.moveRight = true;
		}
		else if (event.key.code == sf::Keyboard::W)
		{
			this->player.moveUp = true;
		}
		else if (event.key.code == sf::Keyboard::S)
		{
			this->player.moveDown = true;
		}
	}

	if (event.type == sf::Event::KeyReleased)
	{
		if (event.key.code == sf::Keyboard::A)
		{
			this->player.moveLeft = false;
		}
		else if (event.key.code == sf::Keyboard::D)
		{
			this->player.moveRight = false;
		}
		else if (event.key.code == sf::Keyboard::W)
		{
			this->player.moveUp = false;
		}
		else if (event.key.code == sf::Keyboard::S)
		{
			this->player.moveDown = false;
		}
	}
}
