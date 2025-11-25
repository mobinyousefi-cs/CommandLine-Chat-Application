#include "chat_server.h"
#include "chat_common.h"

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint16_t port;
    if (parse_port(argv[1], &port) != 0) {
        fprintf(stderr, "Invalid port: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Ignore SIGPIPE so that send() fails gracefully with EPIPE
    signal(SIGPIPE, SIG_IGN);

    chat_server_run(port);
    return EXIT_SUCCESS;
}
