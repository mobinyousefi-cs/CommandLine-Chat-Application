#ifndef CHAT_COMMON_H
#define CHAT_COMMON_H

#include <stdint.h>
#include <stddef.h>

// Global configuration constants
#define MAX_CLIENTS   32
#define MAX_USERNAME  32
#define MAX_MESSAGE   512
#define DEFAULT_PORT  5555

// Create a listening TCP socket bound to 0.0.0.0:port
// Returns the socket file descriptor on success, or -1 on failure.
int create_server_socket(uint16_t port);

// Create a TCP client socket connected to host:port.
// `host` may be an IPv4 address (e.g., "127.0.0.1") or "localhost".
// Returns the socket file descriptor on success, or -1 on failure.
int create_client_socket(const char *host, uint16_t port);

// Parse a port number from string.
// Returns 0 on success and stores the result in *port_out.
// Returns -1 on invalid input.
int parse_port(const char *str, uint16_t *port_out);

// Send the full buffer over the socket, retrying short writes.
// Returns the total number of bytes sent, or -1 on error.
ssize_t send_all(int sockfd, const void *buf, size_t len);

// Receive a single line (terminated by '\n') from the socket.
// At most (maxlen - 1) characters are stored in buf, which is
// always null-terminated. The trailing '\n' is stripped.
//
// Returns:
//   >0  number of bytes read (excluding the null terminator)
//    0  remote closed connection before any data for this line
//   -1  error
ssize_t recv_line(int sockfd, char *buf, size_t maxlen);

#endif // CHAT_COMMON_H
