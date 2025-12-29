#ifndef LOGGER_H
#define LOGGER_H

#include <string>

std::string currentTimestamp();
void logAccess(const std::string& clientIP,
               const std::string& host,
               int port,
               const std::string& requestLine,
               const std::string& action,
               long bytes);

#endif
