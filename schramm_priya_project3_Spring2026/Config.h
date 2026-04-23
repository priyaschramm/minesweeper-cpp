#pragma once

struct Config {
    int cols = 25;
    int rows = 16;
    int mines = 50;
};

Config loadConfig();

