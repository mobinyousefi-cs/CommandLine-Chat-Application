# Command-Line Chat Application (C)

A lightweight, educational command-line chat system implemented in C. It consists of a multi-client chat server and an interactive client, communicating over TCP sockets.

The project showcases:

* POSIX socket programming (TCP/IP)
* Multi-threading with `pthread`
* Basic client/server protocol design
* Clean separation of concerns (server, client, and common utilities)

---

## Project Structure

```text
.
├── Makefile
├── .gitignore
├── include
│   ├── chat_common.h
│   ├── chat_server.h
│   └── chat_client.h
└── src
    ├── chat_common.c
    ├── chat_server.c
    ├── chat_client.c
    ├── server_main.c   # entry point for the server binary
    └── client_main.c   # entry point for the client binary
```

---

## Features

* Multiple clients connected concurrently to one server
* Broadcast messaging (every message is sent to all connected clients)
* Simple text protocol (username + newline-delimited messages)
* Graceful handling of client disconnects
* Clean shutdown when clients exit

---

## Requirements

* POSIX-compatible system (Linux, macOS, WSL, etc.)
* C compiler with C11 support (e.g., `gcc`, `clang`)
* POSIX threads library (`pthread`)

---

## Building the Project

```bash
make
```

This produces two binaries in the `bin/` directory:

* `bin/chat_server`
* `bin/chat_client`

To remove build artifacts:

```bash
make clean
```

---

## Running the Server

Start the server on a given TCP port (e.g., `5555`):

```bash
./bin/chat_server 5555
```

* The server listens on all interfaces (`0.0.0.0`) on the specified port.
* Use `Ctrl+C` to terminate the server process.

---

## Running the Client

Connect a client to the server with a username:

```bash
./bin/chat_client <host> <port> <username>

# Example (localhost):
./bin/chat_client 127.0.0.1 5555 Alice
./bin/chat_client 127.0.0.1 5555 Bob
```

or using `localhost` as hostname:

```bash
./bin/chat_client localhost 5555 Charlie
```

Once connected:

* Type a message and press Enter to send it.
* Messages from all users will appear on your terminal.
* To disconnect, press `Ctrl+D` (EOF) or close the terminal.

---

## Internal Design

### Common Utilities (`chat_common.*`)

* Socket creation helpers for server and client
* Helper for sending all bytes of a message (`send_all`)
* Line-based receive helper (`recv_line`) using `\n` as delimiter
* Simple port parsing and basic error reporting

### Server Logic (`chat_server.*`)

* Maintains an in-memory list of connected clients (up to `MAX_CLIENTS`)
* Each client connection is handled by a dedicated thread
* Incoming messages are broadcast to all connected clients
* On disconnect, the client is removed from the list and resources are cleaned up

### Client Logic (`chat_client.*`)

* Establishes TCP connection to the server
* Sends the chosen username as the first message
* Spawns two threads:

  * **Sender thread**: reads from `stdin` and sends messages to the server
  * **Receiver thread**: reads from the server socket and prints messages to stdout

---

## Notes and Limitations

* This implementation focuses on clarity and educational value rather than raw performance.
* The protocol is intentionally simple (newline-delimited messages, no authentication or encryption).
* Error messages are printed to `stderr` and the process exits on fatal errors.

---

## Possible Extensions

* Add message history logging to a file on the server
* Add private messaging (e.g., `/msg <user> <text>`)
* Support for rooms/channels
* Add TLS encryption (e.g., via OpenSSL) for secure communication
* Implement a simple authentication layer

---

## License

This project is intended for educational and demonstration purposes in C network programming. You can adapt and extend it freely for your own learning and experiments.
