#!/bin/bash

set -e

mkdir -p results/part1
make all

echo "threads,run,elapsed_milliseconds" > results/part1/philosophes.csv
echo "total_threads,producers,consumers,run,elapsed_milliseconds" > results/part1/producer_consumer.csv
echo "total_threads,writers,readers,run,elapsed_milliseconds" > results/part1/reader_writer.csv

for threads in 2 4 8 16 32
do
    for run in 1 2 3 4 5
    do
        start=$(date +%s%N)
        ./bin/philosophes "$threads" > /dev/null
        end=$(date +%s%N)
        elapsed=$(((end - start) / 1000000))
        echo "$threads,$run,$elapsed" >> results/part1/philosophes.csv
    done
done

for total_threads in 2 4 8 16 32
do
    producers=$((total_threads / 2))
    consumers=$((total_threads / 2))
    for run in 1 2 3 4 5
    do
        start=$(date +%s%N)
        ./bin/producer_consumer "$producers" "$consumers" > /dev/null
        end=$(date +%s%N)
        elapsed=$(((end - start) / 1000000))
        echo "$total_threads,$producers,$consumers,$run,$elapsed" >> results/part1/producer_consumer.csv
    done
done

for total_threads in 2 4 8 16 32
do
    writers=$((total_threads / 2))
    readers=$((total_threads / 2))
    for run in 1 2 3 4 5
    do
        start=$(date +%s%N)
        ./bin/reader_writer "$writers" "$readers" > /dev/null
        end=$(date +%s%N)
        elapsed=$(((end - start) / 1000000))
        echo "$total_threads,$writers,$readers,$run,$elapsed" >> results/part1/reader_writer.csv
    done
done