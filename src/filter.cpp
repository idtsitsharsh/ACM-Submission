#include "filter.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <unordered_set> 

std::unordered_set<std::string> loadBlockedDomains(const std::string& filename) {
    std::unordered_set<std::string> blocked;
    std::ifstream file("config/blocked_domains.txt");
    std::string line;
    while (std::getline(file, line)) {
        line.erase(std::remove_if(line.begin(), line.end(), ::isspace), line.end());
        if (!line.empty()) blocked.insert(line);
    }
    return blocked;
}
