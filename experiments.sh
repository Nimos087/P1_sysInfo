#!/bin/bash

set -e

bash src/part1/benchmark_part1.sh

echo
echo "Resultats des philosophes:"
cat results/part1/philosophes.csv

echo
echo "Resultats des producteurs-consommateurs:"
cat results/part1/producer_consumer.csv

echo
echo "Resultats des lecteurs-ecrivains:"
cat results/part1/reader_writer.csv