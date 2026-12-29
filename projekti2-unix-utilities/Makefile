CC = gcc
CFLAGS = -Wall -Werror
PROGRAMS = my-cat my-grep my-zip my-unzip

all: $(PROGRAMS)

# Jokainen ohjelma käännetään samannimisestä .c-tiedostosta
%: %.c
	$(CC) $(CFLAGS) -o $@ $<

# Näyttää ohjelmien toiminnan eri tilanteissa
test: all
	@bash testit.sh

clean:
	rm -f $(PROGRAMS) file.z

.PHONY: all test clean
