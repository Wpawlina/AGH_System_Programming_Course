CC=gcc
CFLAGS= -Wall -g 

all: collatz_static client_static collatz_shared client_shared  client_dynamic



client_static: clientStatic.c
	$(CC) $(CFLAGS) -o clientStatic clientStatic.c -L. -l collatz

client_shared: clientStatic.c libcollatz.so
	$(CC) $(CFLAGS) -o clientShared  clientStatic.c -L. -l collatz -Wl,-rpath .

client_dynamic: clientStatic.c libcollatz.so
	$(CC) $(CFLAGS) -o clientDynamic  clientDynamic.c -l dl

collatz_static: collatz.c
	$(CC) $(CFLAGS) -c  -o collatz_static.o collatz.c
	ar rcs libcollatz.a collatz_static.o

collatz_shared: collatz.c
	$(CC) $(CFLAGS) -fPIC -c -o collatz_shared.o collatz.c
	$(CC) $(CFLAGS) -shared -o libcollatz.so collatz_shared.o



clean:
	rm -f *.o *.a *.so clientStatic clientShared clientDynamic


.PHONY: all clean collatz_static client_static collatz_shared client_shared client_dynamic