#ifndef SIGNAL_HANDLER_H
#define SIGNAL_HANDLER_H

#include <atomic>

extern std::atomic<bool> shutdownRequested;

void setupSignalHandlers();
void handleSignal(int signal);

#endif
