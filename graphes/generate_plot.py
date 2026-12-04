import csv
import statistics
import matplotlib.pyplot as plt


def read_csv(file_name, thread_column):
    measurements = {}

    with open(file_name, newline="") as csv_file:
        rows = csv.DictReader(csv_file)
        for row in rows:
            threads = int(row[thread_column])
            elapsed = float(row["elapsed_milliseconds"])

            if threads not in measurements:
                measurements[threads] = []
            measurements[threads].append(elapsed)
    return measurements


def plot(measurements, title, x_label, file_name):
    threads = sorted(measurements.keys())
    averages = []
    standard_deviations = []

    for count in threads:
        times = measurements[count]
        averages.append(statistics.mean(times))
        standard_deviations.append(statistics.stdev(times))

    plt.errorbar(
        threads,
        averages,
        yerr=standard_deviations,
        marker="o",
        capsize=5,
    )
    plt.title(title)
    plt.xlabel(x_label)
    plt.ylabel("Temps d'exécution (ms)")
    plt.ylim(bottom=0)
    plt.grid(True)
    plt.savefig(file_name)
    plt.close()


philosophes = read_csv("results/part1/philosophes.csv","threads")
plot(
    philosophes,
    "Problème des philosophes",
    "Nombre de philosophes",
    "graphes/philosophes.pdf",
)

producer_consumer = read_csv("results/part1/producer_consumer.csv","total_threads")
plot(
    producer_consumer,
    "Producteurs-consommateurs",
    "Nombre total de threads",
    "graphes/producer_consumer.pdf",
)

reader_writer = read_csv("results/part1/reader_writer.csv","total_threads")
plot(
    reader_writer,
    "Lecteurs-écrivains",
    "Nombre total de threads",
    "graphes/reader_writer.pdf",
)