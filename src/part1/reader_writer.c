#include <pthread.h>
#include <semaphore.h>
#include <stddef.h>
#include <stdlib.h>

#define TOTAL_READS 25400
#define TOTAL_WRITES 6400

static pthread_mutex_t mutex_current_readers = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t mutex_current_writers = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t z = PTHREAD_MUTEX_INITIALIZER;

static sem_t wsem;
static sem_t rsem;
static sem_t start_semaphore;
static size_t current_readers;
static size_t current_writers;
static size_t completed_reads;
static size_t completed_writes;

static void simulate_database_access(void)
{
    for (int i = 0; i < 10000; i++) {
    }
}

static void *reader(void *arg)
{
    (void)arg;

    if (sem_wait(&start_semaphore) != 0) {
        return NULL;
    }

    while (1) {
        pthread_mutex_lock(&z);
        sem_wait(&rsem);
        pthread_mutex_lock(&mutex_current_readers);

        if (completed_reads == TOTAL_READS) {
            pthread_mutex_unlock(&mutex_current_readers);
            sem_post(&rsem);
            pthread_mutex_unlock(&z);
            break;
        }

        current_readers++;
        if (current_readers == 1) {
            sem_wait(&wsem);
        }
        completed_reads++;

        pthread_mutex_unlock(&mutex_current_readers);
        sem_post(&rsem);
        pthread_mutex_unlock(&z);

        simulate_database_access();

        pthread_mutex_lock(&mutex_current_readers);
        current_readers -= 1;
        if (current_readers == 0) {
            sem_post(&wsem);
        }
        pthread_mutex_unlock(&mutex_current_readers);
    }

    return NULL;
}

static void *writer(void *arg)
{
    (void)arg;

    if (sem_wait(&start_semaphore) != 0) {
        return NULL;
    }

    while (1) {
        int finished;

        pthread_mutex_lock(&mutex_current_writers);
        current_writers++;
        if (current_writers == 1) {
            sem_wait(&rsem);
        }
        pthread_mutex_unlock(&mutex_current_writers);

        sem_wait(&wsem);
        finished = completed_writes == TOTAL_WRITES;
        if (!finished) {
            completed_writes++;
            simulate_database_access();
        }
        sem_post(&wsem);

        pthread_mutex_lock(&mutex_current_writers);
        current_writers -= 1;
        if (current_writers == 0) {
            sem_post(&rsem);
        }
        pthread_mutex_unlock(&mutex_current_writers);

        if (finished) {
            break;
        }
    }

    return NULL;
}

int main(int argc, char **argv)
{
    (void)argc;

    size_t writer_count;
    size_t reader_count;
    pthread_t *writers;
    pthread_t *readers;
    size_t writers_created = 0;
    size_t readers_created = 0;
    size_t i;
    int result = 0;

    writer_count = (size_t)strtoull(argv[1], NULL, 10);
    reader_count = (size_t)strtoull(argv[2], NULL, 10);

    writers = malloc(writer_count * sizeof(*writers));
    readers = malloc(reader_count * sizeof(*readers));
    if (writers == NULL || readers == NULL) {
        free(readers);
        free(writers);
        return 1;
    }

    if (sem_init(&wsem, 0, 1) != 0) {
        free(readers);
        free(writers);
        return 1;
    }
    if (sem_init(&rsem, 0, 1) != 0) {
        sem_destroy(&wsem);
        free(readers);
        free(writers);
        return 1;
    }
    if (sem_init(&start_semaphore, 0, 0) != 0) {
        sem_destroy(&rsem);
        sem_destroy(&wsem);
        free(readers);
        free(writers);
        return 1;
    }

    for (i = 0; i < writer_count; i++) {
        if (pthread_create(&writers[i], NULL, writer, NULL) != 0) {
            result = 1;
            break;
        }
        writers_created++;
    }

    if (result == 0) {
        for (i = 0; i < reader_count; i++) {
            if (pthread_create(&readers[i], NULL, reader, NULL) != 0) {
                result = 1;
                break;
            }
            readers_created++;
        }
    }

    for (i = 0; i < writers_created + readers_created; i++) {
        if (sem_post(&start_semaphore) != 0) {
            result = 1;
        }
    }

    for (i = 0; i < writers_created; i++) {
        if (pthread_join(writers[i], NULL) != 0) {
            result = 1;
        }
    }
    for (i = 0; i < readers_created; i++) {
        if (pthread_join(readers[i], NULL) != 0) {
            result = 1;
        }
    }

    sem_destroy(&start_semaphore);
    sem_destroy(&rsem);
    sem_destroy(&wsem);
    free(readers);
    free(writers);

    if (completed_reads != TOTAL_READS || completed_writes != TOTAL_WRITES) {
        return 1;
    }
    return result;
}