#include <pthread.h>
#include <semaphore.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 8
#define TOTAL_ITEMS 131072

typedef struct {
    int id;
} producer_t;

static int buffer[BUFFER_SIZE];
static pthread_mutex_t buffer_mutex;
static size_t read_index;
static size_t write_index;
static size_t produced_count;
static size_t consumed_count;
static sem_t empty_slots;
static sem_t available_items;

static void simulate_cpu_work(void)
{
    for (int i = 0; i < 10000; ++i) {
    }
}

static void *producer(void *argument)
{
    producer_t *state = argument;

    while (1) { //s'arretera quand on atteint BUFFER_SIZE
        simulate_cpu_work();
        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        if (produced_count == TOTAL_ITEMS) {
            pthread_mutex_unlock(&buffer_mutex);
            sem_post(&empty_slots);
            break;
        }

        buffer[write_index] = state->id;
        write_index = (write_index + 1) % BUFFER_SIZE;
        ++produced_count;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&available_items);
    }

    return NULL;
}

static void *consumer(void *argument)
{
    (void)argument;

    while (1) {
        simulate_cpu_work();
        sem_wait(&available_items);
        pthread_mutex_lock(&buffer_mutex);

        if (consumed_count == TOTAL_ITEMS) {
            pthread_mutex_unlock(&buffer_mutex);
            break;
        }

        (void)buffer[read_index];
        read_index = (read_index + 1) % BUFFER_SIZE;
        ++consumed_count;

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }

    return NULL;
}

int main(int argc, char **argv)
{
    size_t producer_count;
    size_t consumer_count;
    pthread_t *producers;
    pthread_t *consumers;
    producer_t *producer_states;
    size_t i;

    producer_count = (size_t)strtoull(argv[1], NULL, 10);
    consumer_count = (size_t)strtoull(argv[2], NULL, 10);

    producers = malloc(producer_count * sizeof(*producers));
    consumers = malloc(consumer_count * sizeof(*consumers));
    producer_states = malloc(producer_count * sizeof(*producer_states));
    if (producers == NULL || consumers == NULL || producer_states == NULL) {
        free(producer_states);
        free(consumers);
        free(producers);
        return 1;
    }

    if (pthread_mutex_init(&buffer_mutex, NULL) != 0) {
        free(producer_states);
        free(consumers);
        free(producers);
        return 1;
    }

    if (sem_init(&empty_slots, 0, BUFFER_SIZE) != 0) {
        pthread_mutex_destroy(&buffer_mutex);
        free(producer_states);
        free(consumers);
        free(producers);
        return 1;
    }

    if (sem_init(&available_items, 0, 0) != 0) {
        sem_destroy(&empty_slots);
        pthread_mutex_destroy(&buffer_mutex);
        free(producer_states);
        free(consumers);
        free(producers);
        return 1;
    }

    for (i = 0; i < consumer_count; ++i) {
        if (pthread_create(&consumers[i], NULL, consumer, NULL) != 0) {
            return 1;
        }
    }

    for (i = 0; i < producer_count; ++i) {
        producer_states[i].id = (int)i;
        if (pthread_create(&producers[i], NULL, producer, &producer_states[i]) != 0) {
            return 1;
        }
    }

    for (i = 0; i < producer_count; ++i) {
        if (pthread_join(producers[i], NULL) != 0) {
            return 1;
        }
    }

    for (i = 0; i < consumer_count; ++i) {
        if (sem_post(&available_items) != 0) {
            return 1;
        }
    }

    for (i = 0; i < consumer_count; ++i) {
        if (pthread_join(consumers[i], NULL) != 0) {
            return 1;
        }
    }

    sem_destroy(&available_items);
    sem_destroy(&empty_slots);
    pthread_mutex_destroy(&buffer_mutex);
    free(producer_states);
    free(consumers);
    free(producers);

    if (produced_count == TOTAL_ITEMS && consumed_count == TOTAL_ITEMS) {
        return 0;
    }
    return 1;
}