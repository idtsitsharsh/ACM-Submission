#ifndef AUTH_H
#define AUTH_H

#include <string>
#include <unordered_map>

std::unordered_map<std::string, std::string> loadCredentials(const std::string& path);

bool validateCredentials(const std::string& authHeader, const std::unordered_map<std::string, std::string>& creds);

std::string base64_decode(const std::string& in);

#endif 
