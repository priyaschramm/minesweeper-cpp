#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>

class Tile {
public:
    bool isMine = false;
    bool isRevealed = false;
    bool isFlagged = false;
    int adjacentMines = 0;

    std::vector<Tile*> adjacentTiles;
    std::optional<sf::Sprite> baseSprite;
    std::optional<sf::Sprite> topSprite;

    int row = 0;
    int col = 0;

    Tile();
    void setPosition(float x, float y);
    bool contains(sf::Vector2f point) const;

};












