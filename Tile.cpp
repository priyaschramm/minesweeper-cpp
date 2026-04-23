#include "Tile.h"
#include "TextureManager.h"
#include <SFML/Graphics.hpp>

Tile::Tile() {
    baseSprite.emplace(TextureManager::getTexture("tile_hidden.png"));
    topSprite.emplace(TextureManager::getTexture("tile_hidden.png"));
}

void Tile::setPosition(float x, float y) {
    baseSprite->setPosition({x, y});
    topSprite->setPosition({x, y});
}

bool Tile::contains(sf::Vector2f point) const {
    return baseSprite->getGlobalBounds().contains(point);
}