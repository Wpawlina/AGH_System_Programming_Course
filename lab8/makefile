CC=gcc
CFLAGS= -Wall -g


all: printer client

printer:
	$(CC) $(CFLAGS) -o printer -lrt -lpthread printer.c


client:
	$(CC) $(CFLAGS) -o client -lrt -lpthread client.c

clean: 
	rm -f printer client

.PHONY: all clean printer client