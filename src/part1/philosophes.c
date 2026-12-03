#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define CYCLES 1000000

typedef struct {
    size_t index;
    size_t count;
    pthread_mutex_t *forks;
} philosopher_t;

static sem_t start_semaphore;

static void *philosopher(void *argument)
{
    philosopher_t *philosopher = argument;
    size_t left = philosopher->index;
    size_t right = (philosopher->index + 1) % philosopher->count;
    size_t first;
    size_t second;
    size_t cycle;

    if (sem_wait(&start_semaphore) != 0) {
        return NULL;
    }

    for (cycle = 0; cycle < CYCLES; ++cycle) {
        if (philosopher->count == 1) {
            pthread_mutex_lock(&philosopher->forks[left]);
            pthread_mutex_unlock(&philosopher->forks[left]);
            continue;
        }

        if (philosopher->index % 2 == 0) {
            first = left;
            second = right;
        } else {
            first = right;
            second = left;
        }

        pthread_mutex_lock(&philosopher->forks[first]);
        pthread_mutex_lock(&philosopher->forks[second]);
        pthread_mutex_unlock(&philosopher->forks[second]);
        pthread_mutex_unlock(&philosopher->forks[first]);

    }

    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t *threads;
    size_t count;
    size_t i;
    pthread_mutex_t *forks;
    philosopher_t *states;
    size_t created = 0;
    int result = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <nombre_de_philosophes>\n", argv[0]);
        return 1;
    }

    count = (size_t)strtoull(argv[1], NULL, 10);
    forks = malloc(count * sizeof(*forks));
    threads = malloc(count * sizeof(*threads));
    states = malloc(count * sizeof(*states));
    if (forks == NULL || threads == NULL || states == NULL) {
        free(states);
        free(threads);
        free(forks);
        return 1;
    }

    for (i = 0; i < count; ++i) {
        if (pthread_mutex_init(&forks[i], NULL) != 0) {
            size_t j;
            for (j = 0; j < i; ++j) {
                pthread_mutex_destroy(&forks[j]);
            }
            free(states);
            free(threads);
            free(forks);
            return 1;
        }
    }

    if (sem_init(&start_semaphore, 0, 0) != 0) {
        for (i = 0; i < count; ++i) {
            pthread_mutex_destroy(&forks[i]);
        }
        free(states);
        free(threads);
        free(forks);
        return 1;
    }

    for (i = 0; i < count; ++i) {
        states[i].index = i;
        states[i].count = count;
        states[i].forks = forks;
        if (pthread_create(&threads[i], NULL, philosopher, &states[i]) != 0) {
            fprintf(stderr, "Echec de creation d'un thread.\n");
            result = 1;
            break;
        }
        ++created;
    }

    for (i = 0; i < created; ++i) {
        if (sem_post(&start_semaphore) != 0) {
            result = 1;
        }
    }

    for (i = 0; i < created; ++i) {
        if (pthread_join(threads[i], NULL) != 0) {
            result = 1;
        }
    }

    sem_destroy(&start_semaphore);
    for (i = 0; i < count; ++i) {
        pthread_mutex_destroy(&forks[i]);
    }
    free(states);
    free(threads);
    free(forks);

    if (created == count) {
        return result;
    }
    return 1;
}