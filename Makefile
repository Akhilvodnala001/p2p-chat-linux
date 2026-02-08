CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

SRC = src/server.c src/client.c src/protocol.c src/utils.c

all: server client

server:
	$(CC) $(CFLAGS) src/server.c src/protocol.c src/utils.c -o server

client:
	$(CC) $(CFLAGS) src/client.c src/protocol.c src/utils.c -o client

clean:
	rm -f server client

