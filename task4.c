#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define LIMIT 20000000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
    int count;
} ThreadArg;

int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int i = 3; i <= (int)sqrt((double)n); i += 2)
        if (n % i == 0) return 0;
    return 1;
}

void *count_primes(void *arg) {
    ThreadArg *t = (ThreadArg *)arg;
    int count = 0;
    for (int i = t->start; i <= t->end; i++)
        if (is_prime(i)) count++;
    t->count = count;
    return NULL;
}

double get_time_sec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main() {
    // Sequential
    double t1 = get_time_sec();
    int seq_count = 0;
    for (int i = 2; i <= LIMIT; i++)
        if (is_prime(i)) seq_count++;
    double t2 = get_time_sec();
    printf("Sequential primes: %d | Time: %.4f sec\n", seq_count, t2 - t1);

    // Parallel
    pthread_t threads[NUM_THREADS];
    ThreadArg args[NUM_THREADS];
    int chunk = LIMIT / NUM_THREADS;

    t1 = get_time_sec();
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start = i * chunk + 1;
        args[i].end = (i == NUM_THREADS - 1) ? LIMIT : (i + 1) * chunk;
        args[i].count = 0;
        pthread_create(&threads[i], NULL, count_primes, &args[i]);
    }

    int par_count = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        par_count += args[i].count;
    }
    t2 = get_time_sec();
    printf("Parallel primes:   %d | Time: %.4f sec\n", par_count, t2 - t1);

    return 0;
}

