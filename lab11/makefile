CC=gcc
CFLAGS= -Wall -g 

all: server client

server:
	$(CC) $(CFLAGS) -o server server.c -lpthread -lm

client:
	$(CC) $(CFLAGS) -o client client.c -lpthread -lm

clean:
	rm -f server client

.PHONY: all clean server client