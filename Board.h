#pragma once
#include "Config.h"
#include "Tile.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>
#include <chrono>

class Board {
private:
    Config config;
    std::vector<std::vector<Tile>> tiles;

    bool debugMode = false;
    bool paused = false;
    bool gameWon = false;
    bool gameLost = false;
    int flags = 0;

    std::string playerName;
    std::optional<sf::Sprite> faceButton;
    std::optional<sf::Sprite> debugButton;
    std::optional<sf::Sprite> pauseButton;
    std::optional<sf::Sprite> leaderboardButton;

    std::chrono::time_point<std::chrono::steady_clock> startTime;
    std::chrono::time_point<std::chrono::steady_clock> pauseStartTime;
    int frozenTime = 0;
    int pausedSeconds = 0;

    void initializeTiles();
    void placeMines();
    void assignNeighbors();
    void setNumbers();
    void updateButtonPositions();

    void revealRecursive(Tile& tile);
    bool checkVictory() const;
    void handleVictory();
    void handleDefeat();
    void drawCounter(sf::RenderWindow& window) const;
    void drawTimer(sf::RenderWindow& window) const;
    int getElapsedSeconds() const;
public:
    Board(const Config& cfg, const std::string& name);
    void reset();
    void draw(sf::RenderWindow& window);
    void handleLeftClick(sf::Vector2f mousePos);
    void handleRightClick(sf::Vector2f mousePos);

    int getWindowWidth() const;
    int getWindowHeight() const;
    bool insideBoard(int row, int col) const;

};

