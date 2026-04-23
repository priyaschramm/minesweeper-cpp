#pragma once
#include "Config.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

struct LeaderboardEntry {
    std::string time;
    std::string name;
    bool isNew = false;
};

class Leaderboard {
private:
    Config config;
    std::vector<LeaderboardEntry> entries;
    void loadFromFile();
public:
    Leaderboard(const Config& cfg);
    std::string buildDisplayString() const;
    void show();
    void addEntry(const std::string& time, const std::string& name);
    void saveToFile() const;
    int timeToSeconds(const std::string& time) const;
};