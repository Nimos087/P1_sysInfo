CC := gcc
CFLAGS := -O0 -Wall -Wextra -Werror -pthread

.PHONY: all part1 benchmark plots clean test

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

benchmark:
	bash src/part1/benchmark_part1.sh

plots:
	python3 graphes/generate_plot.py

clean:
	rm -rf bin
	rm -f graphes/*.pdf results/part1/*.csv