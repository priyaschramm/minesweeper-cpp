#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include "Config.h"
#include "Board.h"
//center text
void setText(sf::Text& text, float x, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    float centerX = bounds.position.x + bounds.size.x / 2.f;
    float centerY = bounds.position.y + bounds.size.y / 2.f;
    text.setOrigin({centerX, centerY});
    text.setPosition({x, y});
}
//format name
std::string formatName(const std::string& input) {
    std::string result = input;
    for (size_t i = 0; i < result.size(); ++i) {
        if (i == 0) {
            result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
        }
        else {
            result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
        }
    }
    return result;
}
//player name
void handleNameInput(char input, std::string& playerName) {
    if (input == '\b') {
        if (!playerName.empty()) {
            playerName.pop_back();
        }
    }
    else if (std::isalpha(static_cast<unsigned char>(input))) {
        if (playerName.size() < 10) {
            playerName += input;
        }
    }
    playerName = formatName(playerName);
}

bool runWelcomeWindow(const Config& config, std::string& playerName) {
    int windowWidth = config.cols * 32;
    int windowHeight = config.rows * 32 + 100;

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(windowWidth), static_cast<unsigned int>(windowHeight)}),
        "Minesweeper", sf::Style::Titlebar | sf::Style::Close);
    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        std::cerr << "Error loading files/font.ttf" << std::endl;
        return false;
    }
    sf::Text title(font, "WELCOME TO MINESWEEPER!", 24);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);
    title.setFillColor(sf::Color::White);
    setText(title, windowWidth / 2.0f, windowHeight / 2.0f - 150);

    sf::Text prompt(font, "Enter your name:", 20);
    prompt.setStyle(sf::Text::Bold);
    prompt.setFillColor(sf::Color::White);
    setText(prompt, windowWidth / 2.0f, windowHeight / 2.0f - 75);

    sf::Text nameText(font, "|", 18);
    nameText.setStyle(sf::Text::Bold);
    nameText.setFillColor(sf::Color::Yellow);
    setText(nameText, windowWidth/ 2.0f, windowHeight / 2.0f - 45);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                char input = static_cast<char>(textEntered->unicode);
                handleNameInput(input, playerName);
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter && !playerName.empty()) {
                    window.close();
                    return true;
                    }
                }
            }
            nameText.setString(playerName + "|");
            setText(nameText, windowWidth / 2.0f, windowHeight / 2.0f - 45);
            window.clear(sf::Color::Blue);
            window.draw(title);
            window.draw(prompt);
            window.draw(nameText);
            window.display();
        }
        return false;
}

void runGameWindow(const Config& config, std::string& playerName) {
    Board board(config, playerName);

    sf::RenderWindow window(
    sf::VideoMode({static_cast<unsigned int>(board.getWindowWidth()), static_cast<unsigned int>(board.getWindowHeight())}),
        "Minesweeper",
        sf::Style::Titlebar | sf::Style::Close
        );

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mousePos(mouse->position);
                if (mouse->button == sf::Mouse::Button::Left) {
                    board.handleLeftClick(mousePos);
                }
                else if (mouse->button == sf::Mouse::Button::Right) {
                    board.handleRightClick(mousePos);
                }
            }
        }

        window.clear(sf::Color::White);
        board.draw(window);
        window.display();
    }
}

int main() {
    Config config = loadConfig();
    std::string playerName;
    if (!runWelcomeWindow(config, playerName)) {
        return 0;
    }
    runGameWindow(config, playerName);
    return 0;
}














