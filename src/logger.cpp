#include "logger.h"
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string currentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto t_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm;
    localtime_r(&t_c, &tm);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void logAccess(const std::string& clientIP,
               const std::string& host,
               int port,
               const std::string& requestLine,
               const std::string& action,
               long bytes) {
    std::ofstream logFile("logs/proxy.log", std::ios::app);
    logFile << currentTimestamp() << " "
            << clientIP << " "
            << host << ":" << port << " "
            << "\"" << requestLine << "\" "
            << action << " "
            << bytes << "\n";
}
