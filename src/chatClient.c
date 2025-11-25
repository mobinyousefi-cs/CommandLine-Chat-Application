#include "chat_client.h"
#include "chat_common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

static volatile sig_atomic_t keep_running = 1;

typedef struct {
    int socket_fd;
} client_context_t;

static void *sender_thread(void *arg)
{
    client_context_t *ctx = (client_context_t *)arg;
    char buffer[MAX_MESSAGE];

    while (keep_running) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            // EOF or error on stdin -> disconnect
            keep_running = 0;
            shutdown(ctx->socket_fd, SHUT_WR);
            break;
        }

        size_t len = strlen(buffer);
        if (len == 0) {
            continue;
        }

        // Ensure newline termination
        if (buffer[len - 1] != '\n') {
            if (len < sizeof(buffer) - 1) {
                buffer[len] = '\n';
                buffer[len + 1] = '\0';
                len++;
            }
        }

        if (send_all(ctx->socket_fd, buffer, len) < 0) {
            keep_running = 0;
            shutdown(ctx->socket_fd, SHUT_WR);
            break;
        }
    }

    return NULL;
}

static void *receiver_thread(void *arg)
{
    client_context_t *ctx = (client_context_t *)arg;
    char buffer[MAX_MESSAGE + MAX_USERNAME + 4];

    while (keep_running) {
        ssize_t n = recv_line(ctx->socket_fd, buffer, sizeof(buffer));
        if (n <= 0) {
            keep_running = 0;
            break;
        }
        printf("%s\n", buffer);
        fflush(stdout);
    }

    return NULL;
}

void chat_client_run(const char *host, uint16_t port, const char *username)
{
    int sockfd = create_client_socket(host, port);
    if (sockfd < 0) {
        fprintf(stderr, "Failed to connect to %s:%u\n", host, (unsigned)port);
        exit(EXIT_FAILURE);
    }

    // Ignore SIGPIPE so that send() errors are reported via errno instead
    signal(SIGPIPE, SIG_IGN);

    // Send username as first line
    char header[MAX_USERNAME + 2];
    snprintf(header, sizeof(header), "%s\n", username);
    if (send_all(sockfd, header, strlen(header)) < 0) {
        fprintf(stderr, "Failed to send username to server\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%u as '%s'. Type messages and press Enter.\n",
           host, (unsigned)port, username);
    printf("Use Ctrl+D (EOF) to disconnect or type '/quit' and press Enter.\n");

    client_context_t ctx = { .socket_fd = sockfd };

    pthread_t sender_tid;
    pthread_t receiver_tid;

    if (pthread_create(&sender_tid, NULL, sender_thread, &ctx) != 0) {
        perror("pthread_create sender");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&receiver_tid, NULL, receiver_thread, &ctx) != 0) {
        perror("pthread_create receiver");
        keep_running = 0;
        pthread_join(sender_tid, NULL);
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    pthread_join(sender_tid, NULL);
    pthread_join(receiver_tid, NULL);

    close(sockfd);
}
