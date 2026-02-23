#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 50000000
#define NUM_THREADS 4

int *array;

typedef struct {
    int start;
    int end;
    int local_max;
} ThreadArg;

void *find_max(void *arg) {
    ThreadArg *t = (ThreadArg *)arg;
    int max = array[t->start];
    for (int i = t->start + 1; i < t->end; i++)
        if (array[i] > max)
            max = array[i];
    t->local_max = max;
    return NULL;
}

double get_time_sec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main() {
    array = malloc(SIZE * sizeof(int));
    srand(42);
    for (int i = 0; i < SIZE; i++)
        array[i] = rand();

    // Sequential
    double t1 = get_time_sec();
    int seq_max = array[0];
    for (int i = 1; i < SIZE; i++)
        if (array[i] > seq_max)
            seq_max = array[i];
    double t2 = get_time_sec();
    printf("Sequential max: %d | Time: %.4f sec\n", seq_max, t2 - t1);

    // Parallel
    pthread_t threads[NUM_THREADS];
    ThreadArg args[NUM_THREADS];
    int chunk = SIZE / NUM_THREADS;

    t1 = get_time_sec();
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start = i * chunk;
        args[i].end = (i == NUM_THREADS - 1) ? SIZE : (i + 1) * chunk;
        pthread_create(&threads[i], NULL, find_max, &args[i]);
    }

    int par_max = array[0];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        if (args[i].local_max > par_max)
            par_max = args[i].local_max;
    }
    t2 = get_time_sec();
    printf("Parallel max:   %d | Time: %.4f sec\n", par_max, t2 - t1);

    free(array);
    return 0;
}
