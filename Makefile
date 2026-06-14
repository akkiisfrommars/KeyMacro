CC=gcc
CFLAGS=-Wall -Wextra -pedantic -std=c99

all: kbis

kbis: main.c
	$(CC) $(CFLAGS) main.c -o kbis

clean:
	rm -f kbis
