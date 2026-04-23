#include "Config.h"
#include <fstream>
#include <iostream>

Config loadConfig() {
    Config config;
    std::ifstream file("files/config.cfg");
    if (!file.is_open()) {
        std::cerr << "Error loading files/config.cfg" << std::endl;
        return config;
    }
    file >> config.cols >> config.rows >> config.mines;
    return config;
}