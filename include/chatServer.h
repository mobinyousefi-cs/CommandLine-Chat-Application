#ifndef CHAT_SERVER_H
#define CHAT_SERVER_H

#include <stdint.h>

// Entry point for the chat server logic.
//
// Binds a listening socket on the given port and serves multiple
// clients concurrently. This function blocks until the process
// is terminated (e.g., with Ctrl+C).
void chat_server_run(uint16_t port);

#endif // CHAT_SERVER_H
