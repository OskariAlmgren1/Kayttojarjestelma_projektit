CC = gcc
CFLAGS = -Wall -Werror

all: wish

wish: wish.c
	$(CC) $(CFLAGS) -o wish wish.c

test: wish
	@bash testit.sh

clean:
	rm -f wish

.PHONY: all test clean
