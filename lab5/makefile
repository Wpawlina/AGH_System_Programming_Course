CC=gcc
CFLAGS= -Wall -g

all: ex1 sender catcher

ex1:
	$(CC) $(CFLAGS) -o ex1/ex1 ex1/ex1.c

sender: 
	$(CC) $(CFLAGS) -o ex2/sender ex2/sender.c

catcher:
	$(CC) $(CFLAGS) -o ex2/catcher ex2/catcher.c




clean:
	rm -f ex1/ex1  ex2/sender ex2/catcher


.PHONY: all clean ex1 sender catcher