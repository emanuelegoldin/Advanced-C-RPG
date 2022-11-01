#include "Slime.h"
#include "ResourcePath.h"
Slime::Slime()
    : Entity()
{
    const ResourcePath path{"assets/characters/slime.png"};
    if(this->texture.loadFromFile(path.path().string(), sf::IntRect(0,0,40,40))){
        this->sprite.setTexture(texture);
    }
}

Slime::~Slime(){}

void Slime::update(const float& dTime){
    (void)dTime;
}

void Slime::render(sf::RenderTarget& target){
    target.draw(this->sprite);
}
