CC = gcc
CFLAGS = -Wall -Werror

all: reverse

reverse: reverse.c
	$(CC) $(CFLAGS) -o reverse reverse.c

test: reverse
	@bash testit.sh

clean:
	rm -f reverse output.txt

.PHONY: all test clean
