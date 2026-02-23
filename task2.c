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
    long long partial_sum;
} ThreadArg;

void *sum_chunk(void *arg) {
    ThreadArg *t = (ThreadArg *)arg;
    long long sum = 0;
    for (int i = t->start; i < t->end; i++)
        sum += array[i];
    t->partial_sum = sum;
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
        array[i] = rand() % 100;

    // Sequential
    double t1 = get_time_sec();
    long long seq_sum = 0;
    for (int i = 0; i < SIZE; i++)
        seq_sum += array[i];
    double t2 = get_time_sec();
    printf("Sequential sum: %lld | Time: %.4f sec\n", seq_sum, t2 - t1);

    // Parallel
    pthread_t threads[NUM_THREADS];
    ThreadArg args[NUM_THREADS];
    int chunk = SIZE / NUM_THREADS;

    t1 = get_time_sec();
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start = i * chunk;
        args[i].end = (i == NUM_THREADS - 1) ? SIZE : (i + 1) * chunk;
        args[i].partial_sum = 0;
        pthread_create(&threads[i], NULL, sum_chunk, &args[i]);
    }

    long long par_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        par_sum += args[i].partial_sum;
    }
    t2 = get_time_sec();
    printf("Parallel sum:   %lld | Time: %.4f sec\n", par_sum, t2 - t1);

    free(array);
    return 0;
}
