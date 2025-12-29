#include "proxy.h"
#include "logger.h"
#include "filter.h"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <string>
#include "config.h"
#include "auth.h"
#include "cache.h"

using namespace std;

LRUCache& getCache() {
    static LRUCache cache(Config::getInt("MAX_CACHE_SIZE"));  
    return cache;
}

string normalize(const string& s) {
    string r = s;
    transform(r.begin(), r.end(), r.begin(), ::tolower);
    return r;
}

void* handleClient(void* arg) {

    LRUCache& httpCache = getCache();

    auto* data = (ClientData*)arg;
    int clientSocket = data->clientSocket;
    auto blockedDomains = data->blockedDomains;
    sockaddr_in clientAddr = data->clientAddr;
    delete data;

    string clientIP = inet_ntoa(clientAddr.sin_addr);
    char buffer[4096];
    string request;

    const size_t MAX_HEADER_SIZE = 16 * 1024;
    while (request.size() < MAX_HEADER_SIZE) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        request.append(buffer, bytes);
        if (request.find("\r\n\r\n") != string::npos) break;
    }

    auto sendErrorResponse = [&](int code, const string& shortMsg, const string& longMsg) {
        string body = "<html><body><h1>" + to_string(code) + " " + shortMsg + "</h1><p>" + longMsg + "</p></body></html>\n";
        string resp =
            "HTTP/1.1 " + to_string(code) + " " + shortMsg + "\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: " + to_string(body.size()) + "\r\n"
            "Connection: close\r\n\r\n" + body;
        send(clientSocket, resp.c_str(), resp.size(), 0);
        close(clientSocket);
    };

    if (request.empty() || request.size() >= MAX_HEADER_SIZE) {
        sendErrorResponse(413, "Payload Too Large", "Request headers exceed 16 KB limit.");
        return nullptr;
    }

    size_t lineEnd = request.find("\r\n");
    if (lineEnd == string::npos) {
        sendErrorResponse(400, "Bad Request", "Missing request line.");
        return nullptr;
    }

    string requestLine = request.substr(0, lineEnd);
    size_t p1 = requestLine.find(' ');
    size_t p2 = requestLine.find(' ', p1 + 1);

    if (p1 == string::npos || p2 == string::npos) {
        sendErrorResponse(400, "Bad Request", "Malformed request line.");
        return nullptr;
    }

    string method = requestLine.substr(0, p1);
    string url = requestLine.substr(p1 + 1, p2 - p1 - 1);
    string version = requestLine.substr(p2 + 1);

    if (method != "GET" && method != "CONNECT") {
        sendErrorResponse(501, "Not Implemented", "Method " + method + " is not supported.");
        return nullptr;
    }

    if (request.find("\r\nHost:") == string::npos) {
        sendErrorResponse(400, "Bad Request", "Missing Host header.");
        return nullptr;
    }

    static auto credentials = loadCredentials(Config::getString("AUTH_FILE"));

    size_t authPos = request.find("Proxy-Authorization:");
    // cout<<authPos<<" "<<string::npos<<endl;
    if (authPos == std::string::npos) {
        string resp =
            "HTTP/1.1 407 Proxy Authentication Required\r\n"
            "Proxy-Authenticate: Basic realm=\"Proxy\"\r\n"
            "Content-Length: 0\r\n"
            "Connection: close\r\n\r\n";
        send(clientSocket, resp.c_str(), resp.size(), 0);
        close(clientSocket);
        return nullptr;
    }

    size_t lineEndAuth = request.find("\n", authPos);  
    if (lineEndAuth == std::string::npos) lineEndAuth = request.size();  

    std::string authHeader = request.substr(authPos + strlen("Proxy-Authorization:"), lineEndAuth - authPos - strlen("Proxy-Authorization:"));

    authHeader.erase(0, authHeader.find_first_not_of(" \t"));
    authHeader.erase(authHeader.find_last_not_of(" \t") + 1);

    // std::cout << "[DEBUG] Auth header: '" << authHeader << "'" << std::endl;

    if (!validateCredentials(authHeader, credentials)) {
        string resp =
            "HTTP/1.1 407 Proxy Authentication Required\r\n"
            "Proxy-Authenticate: Basic realm=\"Proxy\"\r\n"
            "Content-Length: 0\r\n"
            "Connection: close\r\n\r\n";
        send(clientSocket, resp.c_str(), resp.size(), 0);
        close(clientSocket);
        return nullptr;
    }

    string host, path;
    int port = 80;

    if (method == "CONNECT") {
        size_t colonPos = url.find(':');
        host = url.substr(0, colonPos);
        port = (colonPos != string::npos) ? stoi(url.substr(colonPos + 1)) : 443;
    }

    if (method == "GET") {
        if (url.find("http://") == 0) {
            string temp = url.substr(7);
            size_t slashPos = temp.find('/');
            string hostPort = temp.substr(0, slashPos);
            path = (slashPos == string::npos) ? "/" : temp.substr(slashPos);

            size_t colonPos = hostPort.find(':');
            if (colonPos != string::npos) {
                host = hostPort.substr(0, colonPos);
                port = stoi(hostPort.substr(colonPos + 1));
            } else {
                host = hostPort;
            }
        }
    }

    string normHost = normalize(host);
    if (blockedDomains.count(normHost)) {
        string forbiddenBody = "<html><body><h1>403 Forbidden</h1><p>This site is blocked by the proxy.</p></body></html>\n";
        string forbidden =
            "HTTP/1.1 403 Forbidden\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: " + to_string(forbiddenBody.size()) + "\r\n"
            "Connection: close\r\n\r\n" + forbiddenBody;

        send(clientSocket, forbidden.c_str(), forbidden.size(), 0);
        logAccess(clientIP, host, port, requestLine, "BLOCKED", 0);
        close(clientSocket);
        return nullptr;
    }

    string cacheKey = method + " " + url;
    if (method == "GET") {
        string cachedResponse;
        if (httpCache.get(cacheKey, cachedResponse)) {
            send(clientSocket, cachedResponse.c_str(), cachedResponse.size(), 0);
            logAccess(clientIP, host, port, requestLine, "ALLOWED(CACHED)", cachedResponse.size());
            close(clientSocket);
            return nullptr;
        }
    }

    hostent* remoteHost = gethostbyname(host.c_str());
    if (!remoteHost) {
        sendErrorResponse(502, "Bad Gateway", "Cannot resolve host: " + host);
        return nullptr;
    }

    int remoteSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (remoteSocket < 0) {
        sendErrorResponse(502, "Bad Gateway", "Cannot create socket to host.");
        return nullptr;
    }

    sockaddr_in remoteAddr{};
    remoteAddr.sin_family = AF_INET;
    remoteAddr.sin_port = htons(port);
    memcpy(&remoteAddr.sin_addr, remoteHost->h_addr, remoteHost->h_length);

    if (connect(remoteSocket, (sockaddr*)&remoteAddr, sizeof(remoteAddr)) < 0) {
        close(remoteSocket);
        sendErrorResponse(502, "Bad Gateway", "Cannot connect to host.");
        return nullptr;
    }

    if (method == "CONNECT") {
        string resp = "HTTP/1.1 200 Connection Established\r\n\r\n";
        send(clientSocket, resp.c_str(), resp.size(), 0);
        logAccess(clientIP, host, port, requestLine, "ALLOWED", 0);

        fd_set fds;
        int maxfd = (clientSocket > remoteSocket ? clientSocket : remoteSocket) + 1;
        while (true) {
            FD_ZERO(&fds);
            FD_SET(clientSocket, &fds);
            FD_SET(remoteSocket, &fds);

            int ret = select(maxfd, &fds, nullptr, nullptr, nullptr);
            if (ret < 0) break;

            if (FD_ISSET(clientSocket, &fds)) {
                int n = recv(clientSocket, buffer, sizeof(buffer), 0);
                if (n <= 0) break;
                send(remoteSocket, buffer, n, 0);
            }
            if (FD_ISSET(remoteSocket, &fds)) {
                int n = recv(remoteSocket, buffer, sizeof(buffer), 0);
                if (n <= 0) break;
                send(clientSocket, buffer, n, 0);
            }
        }

        close(remoteSocket);
        close(clientSocket);
        return nullptr;
    }

    string forwardReq = method + " " + path + " " + version + "\r\n";
    forwardReq += "Host: " + host + "\r\n";
    forwardReq += "Connection: close\r\n\r\n";
    send(remoteSocket, forwardReq.c_str(), forwardReq.size(), 0);

    long totalBytes = 0;
    string fullResponse;
    while (true) {
        int bytes = recv(remoteSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        totalBytes += bytes;
        send(clientSocket, buffer, bytes, 0);
        if (method == "GET") fullResponse.append(buffer, bytes);
    }

    if (method == "GET") {
        httpCache.put(cacheKey, fullResponse);
    }

    logAccess(clientIP, host, port, requestLine, "ALLOWED", totalBytes);

    close(remoteSocket);
    close(clientSocket);
    return nullptr;
}
