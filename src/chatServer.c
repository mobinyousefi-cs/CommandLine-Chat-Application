#include "chat_server.h"
#include "chat_common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

typedef struct Client {
    int  socket_fd;
    char username[MAX_USERNAME];
} Client;

static Client *clients[MAX_CLIENTS];
static pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

static void add_client(Client *client)
{
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (clients[i] == NULL) {
            clients[i] = client;
            pthread_mutex_unlock(&clients_mutex);
            return;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

static void remove_client(Client *client)
{
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (clients[i] == client) {
            clients[i] = NULL;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

static void broadcast_message(const char *sender, const char *message)
{
    char buffer[MAX_USERNAME + 2 + MAX_MESSAGE + 2]; // [username]: message\n\0

    if (sender != NULL) {
        snprintf(buffer, sizeof(buffer), "[%s]: %s\n", sender, message);
    } else {
        // System message
        snprintf(buffer, sizeof(buffer), "%s\n", message);
    }

    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (clients[i] != NULL) {
            if (send_all(clients[i]->socket_fd, buffer, strlen(buffer)) < 0) {
                // On error, just continue; connection cleanup is handled elsewhere.
            }
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

static void *client_thread(void *arg)
{
    Client *client = (Client *)arg;
    char buffer[MAX_MESSAGE];

    // First message: username
    ssize_t n = recv_line(client->socket_fd, client->username, sizeof(client->username));
    if (n <= 0) {
        close(client->socket_fd);
        remove_client(client);
        free(client);
        return NULL;
    }

    // Announce join
    char join_msg[MAX_USERNAME + 32];
    snprintf(join_msg, sizeof(join_msg), "%s has joined the chat", client->username);
    broadcast_message(NULL, join_msg);

    // Main receive loop
    while (1) {
        n = recv_line(client->socket_fd, buffer, sizeof(buffer));
        if (n <= 0) {
            break; // disconnect or error
        }

        if (strcmp(buffer, "/quit") == 0) {
            break;
        }

        broadcast_message(client->username, buffer);
    }

    // Announce leave
    char leave_msg[MAX_USERNAME + 32];
    snprintf(leave_msg, sizeof(leave_msg), "%s has left the chat", client->username);
    broadcast_message(NULL, leave_msg);

    close(client->socket_fd);
    remove_client(client);
    free(client);
    return NULL;
}

void chat_server_run(uint16_t port)
{
    int server_fd = create_server_socket(port);
    if (server_fd < 0) {
        fprintf(stderr, "Failed to create server socket on port %u\n", (unsigned)port);
        exit(EXIT_FAILURE);
    }

    printf("[server] Listening on port %u...\n", (unsigned)port);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("accept");
            continue;
        }

        // Allocate client structure
        Client *client = (Client *)calloc(1, sizeof(Client));
        if (!client) {
            fprintf(stderr, "Out of memory allocating Client\n");
            close(client_fd);
            continue;
        }
        client->socket_fd = client_fd;

        // Check capacity
        pthread_mutex_lock(&clients_mutex);
        int free_slot = -1;
        for (int i = 0; i < MAX_CLIENTS; ++i) {
            if (clients[i] == NULL) {
                free_slot = i;
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);

        if (free_slot == -1) {
            const char *msg = "Server is full. Try again later.\n";
            send_all(client_fd, msg, strlen(msg));
            close(client_fd);
            free(client);
            continue;
        }

        add_client(client);

        pthread_t tid;
        if (pthread_create(&tid, NULL, client_thread, client) != 0) {
            perror("pthread_create");
            remove_client(client);
            close(client_fd);
            free(client);
            continue;
        }

        pthread_detach(tid);
    }

    close(server_fd);
}
