# Command-Line Chat Application (C)
# Builds both server and client binaries

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude
LDFLAGS := -lpthread

SRCDIR  := src
BINDIR  := bin

SERVER_SRCS := $(SRCDIR)/server_main.c $(SRCDIR)/chat_server.c $(SRCDIR)/chat_common.c
CLIENT_SRCS := $(SRCDIR)/client_main.c $(SRCDIR)/chat_client.c $(SRCDIR)/chat_common.c

SERVER_OBJS := $(SERVER_SRCS:.c=.o)
CLIENT_OBJS := $(CLIENT_SRCS:.c=.o)

.PHONY: all clean dirs

all: dirs $(BINDIR)/chat_server $(BINDIR)/chat_client

$(BINDIR)/chat_server: $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BINDIR)/chat_client: $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

dirs:
	mkdir -p $(BINDIR)

clean:
	rm -f $(SERVER_OBJS) $(CLIENT_OBJS)
	rm -rf $(BINDIR)
