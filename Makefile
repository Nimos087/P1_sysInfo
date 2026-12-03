CC := gcc
CFLAGS := -O0 -Wall -Wextra -Werror -pthread

.PHONY: all part1 clean test

all: part1

part1: bin/philosophes

bin:
	mkdir -p bin

bin/philosophes: src/part1/philosophes.c | bin
	$(CC) $(CFLAGS) src/part1/philosophes.c -o bin/philosophes

test: bin/philosophes
	./bin/philosophes 2
	./bin/philosophes 4
	./bin/philosophes 16

clean:
	rm -rf bin