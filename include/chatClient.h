#ifndef CHAT_CLIENT_H
#define CHAT_CLIENT_H

#include <stdint.h>

// Entry point for the chat client logic.
//
// Connects to the chat server at host:port, sends the chosen
// username as the first message, then starts interactive chat
// (stdin -> server, server -> stdout).
void chat_client_run(const char *host, uint16_t port, const char *username);

#endif // CHAT_CLIENT_H
