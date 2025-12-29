#ifndef FILTER_H
#define FILTER_H

#include <string>
#include <set>
#include <unordered_set>

std::unordered_set<std::string> loadBlockedDomains(const std::string& filename);

#endif
