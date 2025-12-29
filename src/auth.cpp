#include "auth.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include<iostream>

static const std::string base64_chars =
             "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
             "abcdefghijklmnopqrstuvwxyz"
             "0123456789+/";

static inline bool is_base64(unsigned char c) {
    return (isalnum(c) || (c == '+') || (c == '/'));
}

std::string base64_decode(const std::string& encoded_string) {
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];
    std::string ret;

    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_]; in_++;
        if (i ==4) {
            for (i = 0; i <4; i++)
                char_array_4[i] = base64_chars.find(char_array_4[i]);

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; (i < 3); i++)
                ret += char_array_3[i];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j <4; j++)
            char_array_4[j] = 0;

        for (j = 0; j <4; j++)
            char_array_4[j] = base64_chars.find(char_array_4[j]);

        char_array_3[0] = ( char_array_4[0] << 2 ) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = (( char_array_4[1] & 0xf ) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = (( char_array_4[2] & 0x3 ) << 6) + char_array_4[3];

        for (j = 0; (j < i - 1); j++) ret += char_array_3[j];
    }

    return ret;
}

std::unordered_map<std::string, std::string> loadCredentials(const std::string& path) {
    std::unordered_map<std::string, std::string> creds;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find(':');
        if (pos != std::string::npos) {
            std::string user = line.substr(0, pos);
            std::string pass = line.substr(pos + 1);
            creds[user] = pass;
        }
    }
    return creds;
}

bool validateCredentials(const std::string& authHeader, const std::unordered_map<std::string, std::string>& creds) {
    if (authHeader.find("Basic ") != 0) return false;

    std::string encoded = authHeader.substr(6);
    std::string decoded = base64_decode(encoded);

    size_t sep = decoded.find(':');
    if (sep == std::string::npos) return false;

    std::string user = decoded.substr(0, sep);
    std::string pass = decoded.substr(sep + 1);
    // std::cout << "Decoded auth: '" << decoded << "'" << std::endl;
    // std::cout << "Username: '" << user << "', Password: '" << pass << "'" << std::endl;

    return creds.count(user) && creds.at(user) == pass;
}
