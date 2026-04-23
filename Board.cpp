#include "Board.h"
#include "TextureManager.h"
#include <random>
#include <algorithm>
#include "Leaderboard.h"
#include <chrono>
#include <string>

std::string secondsToTime(int totalSeconds) {
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    std::string minuteString = (minutes < 10 ? "0" : "") + std::to_string(minutes);
    std::string secondString = (seconds < 10 ? "0" : "") + std::to_string(seconds);
    return minuteString + ":" + secondString;
}

Board::Board(const Config& cfg, const std::string& name) : config(cfg), playerName(name) {
    reset();
}

int Board::getWindowWidth() const {
    return config.cols * 32;
}


int Board::getWindowHeight() const {
    return config.rows * 32 + 100;
}

bool Board::insideBoard(int row, int col) const {
    return row >= 0 && row < config.rows && col >= 0 && col < config.cols;
}

void Board::reset() {
    debugMode = false;
    paused = false;
    gameWon = false;
    gameLost = false;
    flags = 0;

    startTime = std::chrono::steady_clock::now();
    pausedSeconds = 0;
    frozenTime = 0;

    initializeTiles();
    placeMines();
    assignNeighbors();
    setNumbers();
    updateButtonPositions();
}

void Board::initializeTiles() {
    tiles.clear();
    tiles.resize(config.rows, std::vector<Tile>(config.cols));

    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            tiles[r][c].row = r;
            tiles[r][c].col = c;
            tiles[r][c].isMine = false;
            tiles[r][c].isRevealed = false;
            tiles[r][c].isFlagged = false;
            tiles[r][c].adjacentMines = 0;
            tiles[r][c].adjacentTiles.clear();
            tiles[r][c].baseSprite->setTexture(TextureManager::getTexture("tile_hidden.png"));
            tiles[r][c].setPosition(static_cast<float>(c * 32), static_cast<float>(r * 32));
        }
    }
}
    void Board::placeMines() {
        std::vector<int> positions;
        int totalTiles = config.rows * config.cols;
        for (int i = 0; i < totalTiles; i++) {
            positions.push_back(i);
        }
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(positions.begin(), positions.end(), gen);
        for (int i = 0; i < config.mines; i++) {
            int index = positions[i];
            int row = index / config.cols;
            int col = index % config.cols;
            tiles[row][col].isMine = true;
        }
    }
    void Board::assignNeighbors() {
        for (int r = 0; r < config.rows; r++) {
            for (int c = 0; c < config.cols; c++) {
                tiles[r][c].adjacentTiles.clear();
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        if (dr == 0 && dc == 0) {
                            continue;
                        }
                        int newRow = r + dr;
                        int newCol = c + dc;

                        if (newRow >= 0 && newCol >= 0 && newRow < config.rows && newCol < config.cols) {
                            tiles[r][c].adjacentTiles.push_back(&tiles[newRow][newCol]);
                        }
                    }
                }
            }
    }
}

void Board::setNumbers() {
    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            int count = 0;
            for (Tile* neighbor : tiles[r][c].adjacentTiles) {
                if (neighbor->isMine) {
                    count++;
                }
            }
            tiles[r][c].adjacentMines = count;
        }
    }
}
void Board::updateButtonPositions() {
    faceButton.emplace(TextureManager::getTexture("face_happy.png"));
    debugButton.emplace(TextureManager::getTexture("debug.png"));
    pauseButton.emplace(TextureManager::getTexture("pause.png"));
    leaderboardButton.emplace(TextureManager::getTexture("leaderboard.png"));

    float buttonY = 32 * (config.rows + 0.5f);

    faceButton->setPosition({((config.cols / 2.0f) * 32) -32, buttonY});
    debugButton->setPosition({(config.cols * 32.0f) -304, buttonY});
    pauseButton->setPosition({(config.cols * 32.0f) -240, buttonY});
    leaderboardButton->setPosition({(config.cols * 32.0f) -176, buttonY});
}

void Board::draw(sf::RenderWindow& window) {
    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            Tile& tile = tiles[r][c];
            if (paused || tile.isRevealed) {
                tile.baseSprite->setTexture(TextureManager::getTexture("tile_revealed.png"));
            }
            else {
                tile.baseSprite->setTexture(TextureManager::getTexture("tile_hidden.png"));
            }
            window.draw(*tile.baseSprite);
            if (paused) {
                continue;
            }
            if (tile.isFlagged && !tile.isRevealed) {
                tile.topSprite->setTexture(TextureManager::getTexture("flag.png"));
                tile.topSprite->setPosition(tile.baseSprite->getPosition());
                window.draw(*tile.topSprite);
            }
            else if (tile.isRevealed && tile.isMine) {
                tile.topSprite->setTexture(TextureManager::getTexture("mine.png"));
                tile.topSprite->setPosition(tile.baseSprite->getPosition());
                window.draw(*tile.topSprite);
            }
            else if (tile.isRevealed && tile.adjacentMines > 0) {
                std::string textureName = "number_" + std::to_string(tile.adjacentMines) + ".png";
                tile.topSprite->setTexture(TextureManager::getTexture(textureName));
                tile.topSprite->setPosition(tile.baseSprite->getPosition());
                window.draw(*tile.topSprite);
            }
            else if (debugMode && tile.isMine && !tile.isRevealed) {
                tile.topSprite->setTexture(TextureManager::getTexture("mine.png"));
                tile.topSprite->setPosition(tile.baseSprite->getPosition());
                window.draw(*tile.topSprite);
            }
        }
    }
    window.draw(*faceButton);
    window.draw(*debugButton);
    window.draw(*leaderboardButton);
    window.draw(*pauseButton);
    drawCounter(window);
    drawTimer(window);
}

void Board::handleLeftClick(sf::Vector2f mousePos) {
    if (faceButton->getGlobalBounds().contains(mousePos)) {
        reset();
        return;
    }

    if (leaderboardButton->getGlobalBounds().contains(mousePos)) {
        bool wasPaused = paused;

        if (!paused) {
            paused = true;
            frozenTime = getElapsedSeconds();
            pauseStartTime = std::chrono::steady_clock::now();
        }
        Leaderboard leaderboard(config);
        leaderboard.show();

        if (!wasPaused) {
            paused = false;
            auto now = std::chrono::steady_clock::now();
            pausedSeconds += static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(now - pauseStartTime).count());
        }
        return;
    }
    if (pauseButton->getGlobalBounds().contains(mousePos)) {
        if (!gameWon && !gameLost) {
            if (!paused) {
                paused = true;
                frozenTime = getElapsedSeconds();
                pauseStartTime = std::chrono::steady_clock::now();
                pauseButton->setTexture(TextureManager::getTexture("play.png"));
            }
            else {
                paused = false;
                auto now = std::chrono::steady_clock::now();
                pausedSeconds += static_cast<int> (
                    std::chrono::duration_cast<std::chrono::seconds>(now - pauseStartTime).count()
                    );
                pauseButton->setTexture(TextureManager::getTexture("pause.png"));
            }
        }
        return;
    }
    if (gameWon || gameLost) {
        return;
    }

    if (paused) {
        return;
    }

    if (debugButton->getGlobalBounds().contains(mousePos)) {
        debugMode = !debugMode;
        return;
    }
    int col = static_cast<int>(mousePos.x) / 32;
    int row = static_cast<int>(mousePos.y) / 32;

    if (!insideBoard(row, col)) {
        return;
    }

    Tile& tile = tiles[row][col];
            if (tile.isFlagged || tile.isRevealed) {
                return;
            }
            if (tile.isMine) {
                tile.isRevealed = true;
                    handleDefeat();
                    return;
                }
                if (tile.adjacentMines == 0) {
                    revealRecursive(tile);
                }
                else {
                    tile.isRevealed = true;
                }
                if (checkVictory()) {
                    handleVictory();
                }
            }

void Board::handleRightClick(sf::Vector2f mousePos) {
    if (gameWon || gameLost || paused) {
        return;
    }
    int col = static_cast<int>(mousePos.x) / 32;
    int row = static_cast<int>(mousePos.y) / 32;

    if (!insideBoard(row, col)) {
        return;
    }
    Tile& tile = tiles[row][col];
                if (tile.isRevealed) {
                    return;
                }
                if (tile.isFlagged) {
                    tile.isFlagged = false;
                    flags--;
                }
                else {
                    tile.isFlagged = true;
                    flags++;
                }
            }


void Board::revealRecursive(Tile& tile) {
    if (tile.isFlagged || tile.isMine || tile.isRevealed) {
        return;
    }
    tile.isRevealed = true;
    if (tile.adjacentMines != 0) {
        return;
    }
    for (Tile* neighbor : tile.adjacentTiles) {
            revealRecursive(*neighbor);
    }
}

bool Board::checkVictory() const {
    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            const Tile& tile = tiles[r][c];
            if (!tile.isMine && !tile.isRevealed) {
                return false;
            }
        }
    }
    return true;
}

void Board::handleVictory() {
    gameWon = true;
    frozenTime = getElapsedSeconds();
    faceButton->setTexture(TextureManager::getTexture("face_win.png"));

    Leaderboard leaderboard(config);
    leaderboard.addEntry(secondsToTime(frozenTime), playerName);
    leaderboard.saveToFile();

    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            Tile& tile = tiles[r][c];
            if (tile.isMine && !tile.isFlagged) {
                tile.isFlagged = true;
                flags++;
            }
        }
    }
}

void Board::handleDefeat() {
    gameLost = true;
    frozenTime = getElapsedSeconds();
    faceButton->setTexture(TextureManager::getTexture("face_lose.png"));
    for (int r = 0; r < config.rows; r++) {
        for (int c = 0; c < config.cols; c++) {
            if (tiles[r][c].isMine) {
                tiles[r][c].isRevealed = true;
            }
        }
    }
}

void Board::drawCounter(sf::RenderWindow& window) const {
    int counterValue = config.mines - flags;
    float y = 32 * (config.rows + 0.5f) + 16;
    if (counterValue < 0) {
        sf::Sprite minus(TextureManager::getTexture("digits.png"));
        minus.setTextureRect(sf::IntRect({210,0},{21,32}));
        minus.setPosition({12,y});
        window.draw(minus);
    }
    int absValue = std::abs(counterValue);
    int hundreds = absValue / 100;
    int tens = (absValue / 10) % 10;
    int ones = absValue % 10;

    sf::Sprite digit1(TextureManager::getTexture("digits.png"));
    digit1.setTextureRect(sf::IntRect({hundreds*21,0},{21,32}));
    digit1.setPosition({33,y});
    window.draw(digit1);

    sf::Sprite digit2(TextureManager::getTexture("digits.png"));
    digit2.setTextureRect(sf::IntRect({tens*21,0},{21,32}));
    digit2.setPosition({54,y});
    window.draw(digit2);

    sf::Sprite digit3(TextureManager::getTexture("digits.png"));
    digit3.setTextureRect(sf::IntRect({ones*21,0},{21,32}));
    digit3.setPosition({75,y});
    window.draw(digit3);
}

int Board::getElapsedSeconds() const {
    if (gameWon || gameLost) {
        return frozenTime;
    }
    if (paused) {
        return frozenTime;
    }
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
    return static_cast<int>(elapsed) - pausedSeconds;
}

void Board::drawTimer(sf::RenderWindow& window) const {
    int totalSeconds = getElapsedSeconds();

    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    int minuteTens = minutes / 10;
    int minuteOnes = minutes % 10;
    int secondTens = seconds / 10;
    int secondOnes = seconds % 10;

    float y = 32 * (config.rows + 0.5f) + 16;
    float minuteX = (config.cols * 32.0f) - 97;
    float secondX = (config.cols * 32.0f) - 54;

    sf::Sprite m1(TextureManager::getTexture("digits.png"));
    m1.setTextureRect(sf::IntRect({minuteTens * 21, 0}, {21, 32}));
    m1.setPosition({minuteX,y});
    window.draw(m1);

    sf::Sprite m2(TextureManager::getTexture("digits.png"));
    m2.setTextureRect(sf::IntRect({minuteOnes * 21,0}, {21,32}));
    m2.setPosition({minuteX + 21,y});
    window.draw(m2);

    sf::Sprite s1(TextureManager::getTexture("digits.png"));
    s1.setTextureRect(sf::IntRect({secondTens * 21,0}, {21,32}));
    s1.setPosition({secondX,y});
    window.draw(s1);

    sf::Sprite s2(TextureManager::getTexture("digits.png"));
    s2.setTextureRect(sf::IntRect({secondOnes * 21,0}, {21,32}));
    s2.setPosition({secondX + 21,y});
    window.draw(s2);


}