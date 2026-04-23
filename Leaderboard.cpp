#include "Leaderboard.h"
#include <iostream>
#include <fstream>
#include <sstream>


Leaderboard::Leaderboard(const Config& cfg) : config(cfg) {
    loadFromFile();
}

void Leaderboard::loadFromFile() {
    entries.clear();
    std::ifstream file("files/leaderboard.txt");
    if (!file.is_open()) {
        std::cerr << "Error loading files/leaderboard.txt" << std::endl;
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string time;
        std::string name;

        if (std::getline(ss, time, ',') && std::getline(ss, name)) {
            entries.push_back({time, name, false});
        }
    }
}

std::string Leaderboard::buildDisplayString() const {
    std::string result;
    for (size_t i = 0; i < entries.size(); i++) {
        result += std::to_string(i +1) + ".\t" + entries[i].time + "\t" + entries[i].name;

        if (entries[i].isNew) {
            result += "*";
        }

        if (i != entries.size() - 1) {
            result += "\n\n";
        }
    }
    return result;
}

void setLeaderboardText(sf::Text& text, float x, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({
    bounds.position.x + bounds.size.x / 2.f,
    bounds.position.y + bounds.size.y / 2.f});

    text.setPosition({x, y});
}

void Leaderboard::show() {
    int windowWidth = config.cols * 16;
    int windowHeight = config.rows * 16 + 50;

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(windowWidth), static_cast<unsigned int>(windowHeight)}),
        "Leaderboard", sf::Style::Titlebar | sf::Style::Close);

    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        std::cerr << "Error loading files/font.ttf" << std::endl;
        return;
    }
    sf::Text title(font, "LEADERBOARD", 20);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);
    title.setFillColor(sf::Color::White);
    setLeaderboardText(title, windowWidth / 2.0f, windowHeight / 2.0f - 120);

    sf::Text content(font, buildDisplayString(), 18);
    content.setFillColor(sf::Color::White);
    content.setStyle(sf::Text::Bold);
    setLeaderboardText(content, windowWidth / 2.0f, windowHeight / 2.0f + 20);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.clear(sf::Color::Blue);
        window.draw(title);
        window.draw(content);
        window.display();
    }
}

int Leaderboard::timeToSeconds(const std::string& time) const {
    int minutes = std::stoi(time.substr(0,2));
    int seconds = std::stoi(time.substr(3,2));
    return minutes * 60 + seconds;
}

void Leaderboard::addEntry(const std::string& time, const std::string& name) {
    LeaderboardEntry newEntry{time, name, true};
    auto insertPos = entries.begin();
    for (auto& entry : entries) {
        entry.isNew = false;
    }
    while (insertPos != entries.end() && timeToSeconds(insertPos->time) <= timeToSeconds(time)) {
        insertPos++;
    }
    entries.insert(insertPos, newEntry);
    if (entries.size() > 5) {
        entries.pop_back();
    }
}

void Leaderboard::saveToFile() const {
    std::ofstream file("files/leaderboard.txt");

    if (!file.is_open()) {
        std::cerr << "Error writing files/leaderboard.txt" << std::endl;
        return;
    }
    for (size_t i = 0; i < entries.size(); i++) {
        file << entries[i].time << "," << entries[i].name;
        if (i != entries.size() - 1) {
            file << "\n";
        }
    }
}
