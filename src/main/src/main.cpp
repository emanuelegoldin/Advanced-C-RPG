#include "Game.h"

int main()
{
    Game game;

    game.run();

    return 0;

    // sf::RenderWindow window(sf::VideoMode(400, 400), "SFML works!");
    // sf::Sprite player;
    // sf::Texture playerTexture;
    // if (!playerTexture.loadFromFile("../assets/characters/player.png", sf::IntRect(0,0,40,40))) {
    //    return 1;
    // }
    // player.setTexture(playerTexture);

    // bool orientationRight = true;

    // while (window.isOpen())
    // {
    //    sf::Event event;
    //    while (window.pollEvent(event))
    //    {
    //        if (event.type == sf::Event::Closed)
    //            window.close();
    //    }

    //    window.clear();
    //    window.draw(player);
    //    window.display();
    //    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    //    {
    //        // left key is pressed: move our character
    //        if (!orientationRight) {
    //            player.setOrigin({ 0, 0 });
    //            player.scale({ -1, 1 });
    //            orientationRight = true;
    //        }
    //        if (!(player.getPosition().x + player.getGlobalBounds().width >= window.getDefaultView().getSize().x)) {
    //            player.move(0.1f, 0.f);
    //        }
    //    }
    //    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
    //        if (orientationRight) {
    //            player.setOrigin({ player.getLocalBounds().width, 0 });
    //            player.scale({ -1, 1 });
    //            orientationRight = false;
    //        }
    //        if (!(player.getPosition().x <= 0.f)) {
    //            player.move(-0.1f, 0.f);
    //        }
    //    }

    //    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    //        if (!(player.getPosition().y <= 0.f)) {
    //            player.move(0.f, -0.1f);
    //        }
    //    }

    //    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    //        if (!(player.getPosition().y + player.getGlobalBounds().height >= window.getDefaultView().getSize().y)) {
    //            player.move(0.f, 0.1f);
    //        }
    //    }
    // }

    // return 0;
}