CC=gcc
CFLAGS=-Wall -g

all: ex1 ex2

ex1: 
	$(CC) $(CFLAGS) -o ex1/ex1 ex1/ex1.c -lm

ex2:
	$(CC) $(CFLAGS) -o ex2/main ex2/main.c
	$(CC) $(CFLAGS) -o ex2/calc ex2/calc.c -lm

clean:
	rm -f ex1/ex1 ex2/main ex2/calc ex2/calculate ex2/result calculate result

.PHONY: all clean ex1 ex2
