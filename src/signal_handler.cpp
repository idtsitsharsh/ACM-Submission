#include "signal_handler.h"
#include <csignal>
#include <iostream>
#include <unistd.h>

std::atomic<bool> shutdownRequested(false);

void handleSignal(int signal) {
    shutdownRequested.store(true);
    const char msg[] = "\n[INFO] Shutdown signal received\n";
    write(STDERR_FILENO, msg, sizeof(msg) - 1);
}

void setupSignalHandlers() {
    struct sigaction sa{};
    sa.sa_handler = handleSignal;
    sigemptyset(&sa.sa_mask);

    // sa.sa_flags = SA_RESTART;

    sigaction(SIGINT, &sa, nullptr);
    sigaction(SIGTERM, &sa, nullptr);
}
