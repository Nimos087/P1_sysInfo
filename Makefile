CC := gcc
CFLAGS := -O0 -Wall -Wextra -Werror -pthread

.PHONY: all part1 clean test

all: part1

part1: bin/philosophes bin/producer_consumer bin/reader_writer

bin:
	mkdir -p bin

bin/philosophes: src/part1/philosophes.c | bin
	$(CC) $(CFLAGS) src/part1/philosophes.c -o bin/philosophes

bin/producer_consumer: src/part1/producer_consumer.c | bin
	$(CC) $(CFLAGS) src/part1/producer_consumer.c -o bin/producer_consumer

bin/reader_writer: src/part1/reader_writer.c | bin
	$(CC) $(CFLAGS) src/part1/reader_writer.c -o bin/reader_writer

test: bin/philosophes bin/producer_consumer bin/reader_writer
	./bin/philosophes 2
	./bin/philosophes 4
	./bin/philosophes 16
	./bin/producer_consumer 1 1
	./bin/reader_writer 1 1

clean:
	rm -rf bin