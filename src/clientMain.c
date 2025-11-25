#include "chat_client.h"
#include "chat_common.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <port> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *host = argv[1];
    const char *port_str = argv[2];
    const char *username = argv[3];

    if (username[0] == '\0') {
        fprintf(stderr, "Username must not be empty.\n");
        return EXIT_FAILURE;
    }

    uint16_t port;
    if (parse_port(port_str, &port) != 0) {
        fprintf(stderr, "Invalid port: %s\n", port_str);
        return EXIT_FAILURE;
    }

    chat_client_run(host, port, username);
    return EXIT_SUCCESS;
}
