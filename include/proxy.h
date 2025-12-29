#ifndef PROXY_H
#define PROXY_H

#include <string>
#include <unordered_set>
#include <netinet/in.h>   
#include "cache.h"

struct ClientData {
    int clientSocket;
    sockaddr_in clientAddr;
    std::unordered_set<std::string> blockedDomains;
};

std::string normalize(const std::string& s);

void* handleClient(void* arg);

#endif
