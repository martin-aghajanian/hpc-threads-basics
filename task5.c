#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <sched.h>

#define NUM_THREADS 4
#define ITERATIONS  500000000L

void *cpu_burn(void *arg) {
    int tid = *(int *)arg;
    volatile long x = 0;

    // Print before the heavy loop
    printf("[Before loop] Thread %d | pthread_id: %lu | CPU core: %d\n",
           tid, pthread_self(), sched_getcpu());

    for (long i = 0; i < ITERATIONS; i++)
        x += i;

    // Print after the heavy loop (OS may have migrated the thread)
    printf("[After loop]  Thread %d | pthread_id: %lu | CPU core: %d\n",
           tid, pthread_self(), sched_getcpu());

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    printf("Main thread on CPU core: %d\n\n", sched_getcpu());

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, cpu_burn, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    return 0;
}
