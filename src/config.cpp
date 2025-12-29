#include "config.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::unordered_map<std::string, std::string> Config::values;

bool Config::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        values[key] = value;
    }
    return true;
}

int Config::getInt(const std::string& key) {
    if (values.find(key) == values.end()) {
        std::cerr << "[CONFIG ERROR] Missing key: " << key << std::endl;
        exit(1);
    }
    return std::stoi(values[key]);
}

std::string Config::getString(const std::string& key) {
    return values[key];
}
