#include <iostream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <unistd.h>  
#include "proxy.h"
#include "filter.h"
#include "config.h"
#include "signal_handler.h"

using namespace std;

int main() {    
    setupSignalHandlers();
    if (!Config::load("config/server.conf")) {
        std::cerr << "Failed to load config file\n";
        return 1;
    }

    auto blockedDomains = loadBlockedDomains(Config::getString("BLOCKLIST_FILE"));

    int PORT = Config::getInt("LISTEN_PORT");

    int serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket < 0) return 1;

    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(PORT);
    srv.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&srv, sizeof(srv)) < 0) return 1;
    if (listen(serverSocket, 5) < 0) return 1;

    cout << "Listening on port " << PORT << endl;

    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        int clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientLen);
        if (clientSocket < 0) {
            // cout<<EINTR<<" "<<errno<<" "<<shutdownRequested.load()<<endl;
            if (errno == EINTR && shutdownRequested.load()) {
                std::cout << "[INFO] accept() interrupted, shutting down server loop\n";
                break;
            }
            perror("accept");
            continue;
        }

        ClientData* data = new ClientData{clientSocket, clientAddr, blockedDomains};
        pthread_t tid;
        pthread_create(&tid, nullptr, handleClient, data);
        pthread_detach(tid);
    }

    close(serverSocket);
    return 0;
}
