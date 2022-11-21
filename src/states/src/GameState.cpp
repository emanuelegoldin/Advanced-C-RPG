#include "GameState.h"
#include "CombatState.h"
#include "MainMenuState.h"

GameState::GameState(sf::RenderWindow &window)
        : State(window), windowSize(window.getSize()) {
    window.setKeyRepeatEnabled(false);

    this->initDeferredRender();
    this->initView();
    this->initMap();
    this->player.setPosition(32.f, 64.f);
}

GameState::~GameState()
= default;

void GameState::initDeferredRender() {
    this->renderTexture.create(this->windowSize.x, this->windowSize.y);

    this->renderSprite.setTexture(this->renderTexture.getTexture());
    this->renderSprite.setTextureRect(sf::IntRect(0, 0, this->windowSize.x, this->windowSize.y));
}

void GameState::initView() {
    this->view.setSize(sf::Vector2f(this->windowSize.x, this->windowSize.y));
    this->view.setCenter(sf::Vector2f(this->windowSize.x / 2, this->windowSize.y / 2));
    this->view.zoom(0.5f);
}

void GameState::initMap() {
    // Parse map from map file
    const ResourcePath mapPath("assets/maps/TestMap.json");
    std::string mapContent = readFile(mapPath.path().string());
    Map map(mapContent);

    // Parse tileSets from map
    tileSetMaps = map.getTileSetMap();
    for (auto &tileSetMap: tileSetMaps) {
        const ResourcePath tileSetMapPath("assets/tilesets/" + tileSetMap.getSource());
        TileSet tileSet(tileSetMap.getFirstGId(), readFile(tileSetMapPath.path().string()));
        tileSets.push_back(tileSet);
    }

    // Get tiles/background from map
    layers = map.getLayers();
    for (auto &layer: layers) {
        if (layer.getType() == "tilelayer") {
            tileMapRender.emplace_back();
            tileMapRender.back().load(findTileSet(layer), layer);
        } else if (layer.getType() == "imagelayer") {
            background.loadFromFile(layer.getImage());
        }
    }
}

std::string GameState::readFile(const std::string& filename) {
    std::ifstream in(filename);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    return contents;
}

const TileSet &GameState::findTileSet(Layer& layer) {
    for (auto tileId : layer.getData()) {
        if (tileId != 0) {
            for (auto& tileSet : tileSets) {
                if (tileId >= tileSet.getFirstGid()) {
                    return tileSet;
                }
            }
        }
    }
    throw std::invalid_argument("The given layer does not have a corresponding tile set");
}

void GameState::pause()
{
	this->status = StateStatus::Paused;
    this->player.moveLeft = false;
    this->player.moveDown = false;
    this->player.moveRight = false;
    this->player.moveUp = false;
	std::cout << "GameState paused!" << std::endl;
}

void GameState::resume()
{
    this->status = StateStatus::Running;
	std::cout << "GameState resumed!" << std::endl;
}

void GameState::update(const sf::Time& dTime)
{
	this->updateMousePositions(std::optional<std::reference_wrapper<sf::View>> { view });
	this->updateView();
    this->player.update(dTime);
}

void GameState::render(sf::RenderTarget& target)
{
    // Draw everything to renderTexture
    this->renderTexture.clear();
    this->renderTexture.setView(this->view);
    for (size_t i = tileMapRender.size(); i > 0; i--) {
        this->renderTexture.draw(tileMapRender[i - 1]);
    }
	this->player.render(this->renderTexture);
    this->renderTexture.setView(this->window.getDefaultView());

    // Draw renderTexture on target
    this->renderTexture.display();
    target.draw(this->renderSprite);
}

void GameState::handleEvent(const sf::Event& event, const sf::Time& dTime)
{
	(void)dTime;
	if (event.type == sf::Event::KeyPressed)
	{
		if (event.key.code == sf::Keyboard::Escape)
		{
			if (this->getStatus() != StateStatus::Paused) {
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
        else if (event.key.code == sf::Keyboard::C)
        {
            std::cout << "C Pressed" << std::endl;
            this->pushNewState(StateType::Combat);
        }
        else if (event.key.code == sf::Keyboard::Q)
        {
            this->status = StateStatus::Finished;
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

void GameState::updateView() {
    this->view.setCenter(this->player.getPosition());

    this->viewGridPosition.x = static_cast<int>(this->view.getCenter().x) / 16;
    this->viewGridPosition.y = static_cast<int>(this->view.getCenter().y) / 16;
}

const Player& GameState::getPlayer() const {
	return player;
}
