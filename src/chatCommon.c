#include "chat_common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

int parse_port(const char *str, uint16_t *port_out)
{
    char *endptr = NULL;
    long value = strtol(str, &endptr, 10);
    if (endptr == str || *endptr != '\0') {
        return -1;
    }
    if (value <= 0 || value > 65535) {
        return -1;
    }
    *port_out = (uint16_t)value;
    return 0;
}

int create_server_socket(uint16_t port)
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sockfd);
        return -1;
    }

    if (listen(sockfd, SOMAXCONN) < 0) {
        perror("listen");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

int create_client_socket(const char *host, uint16_t port)
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    const char *target = host;
    if (strcmp(host, "localhost") == 0) {
        target = "127.0.0.1";
    }

    if (inet_pton(AF_INET, target, &addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid IPv4 address: %s\n", host);
        close(sockfd);
        return -1;
    }

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

ssize_t send_all(int sockfd, const void *buf, size_t len)
{
    const char *p = (const char *)buf;
    size_t total = 0;

    while (total < len) {
        ssize_t n = send(sockfd, p + total, len - total, 0);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("send");
            return -1;
        }
        if (n == 0) {
            break;
        }
        total += (size_t)n;
    }

    return (ssize_t)total;
}

ssize_t recv_line(int sockfd, char *buf, size_t maxlen)
{
    if (maxlen == 0) {
        errno = EINVAL;
        return -1;
    }

    size_t total = 0;
    int last_n = 0;

    while (total < maxlen - 1) {
        char c;
        ssize_t n = recv(sockfd, &c, 1, 0);
        if (n > 0) {
            last_n = (int)n;
            if (c == '\n') {
                break;
            }
            buf[total++] = c;
        } else if (n == 0) {
            // peer closed connection
            last_n = 0;
            break;
        } else {
            if (errno == EINTR) {
                continue;
            }
            perror("recv");
            return -1;
        }
    }

    buf[total] = '\0';

    if (total == 0 && last_n == 0) {
        return 0; // no data, connection closed
    }

    return (ssize_t)total;
}
