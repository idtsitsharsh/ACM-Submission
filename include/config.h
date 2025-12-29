#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <unordered_map>

class Config {
public:
    static bool load(const std::string& filename);

    static int getInt(const std::string& key);
    static std::string getString(const std::string& key);

private:
    static std::unordered_map<std::string, std::string> values;
};

#endif
