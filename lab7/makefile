CC= gcc
CFLAGS= -Wall -g

all: server client

server: 
	$(CC) $(CFLAGS) -o server.o server.c

client: 
	$(CC) $(CFLAGS) -o client.o client.c

clean: 
	rm -f *.o

.PHONY: all clean