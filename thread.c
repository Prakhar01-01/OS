#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 10000000
#define NUM_THREADS 4

int array[SIZE];
long long total_sum = 0;
pthread_mutex_t lock;

/* Structure to store thread information */
typedef struct
{
    int start;
    int end;
} ThreadData;

/* Function executed by each thread */
void *calculate_sum(void *arg)
{
    ThreadData *data = (ThreadData *)arg;
    long long local_sum = 0;

    for (int i = data->start; i < data->end; i++)
    {
        local_sum += array[i];
    }

    /* Critical Section */
    pthread_mutex_lock(&lock);
    total_sum += local_sum;
    pthread_mutex_unlock(&lock);

    pthread_exit(NULL);
}

/* Single-threaded calculation */
long long single_thread_sum()
{
    long long sum = 0;

    for (int i = 0; i < SIZE; i++)
    {
        sum += array[i];
    }

    return sum;
}

/* Calculate time difference */
double time_difference(struct timespec start,
                       struct timespec end)
{
    return (end.tv_sec - start.tv_sec) +
           (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    struct timespec start, end;
    double single_time, multi_time;

    /* Initialize array */
    for (int i = 0; i < SIZE; i++)
    {
        array[i] = 1;
    }

    /* Single-threaded execution */
    clock_gettime(CLOCK_MONOTONIC, &start);

    long long single_sum = single_thread_sum();

    clock_gettime(CLOCK_MONOTONIC, &end);

    single_time = time_difference(start, end);

    /* Multithreaded execution */
    total_sum = 0;

    pthread_mutex_init(&lock, NULL);

    clock_gettime(CLOCK_MONOTONIC, &start);

    int portion = SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_data[i].start = i * portion;

        if (i == NUM_THREADS - 1)
            thread_data[i].end = SIZE;
        else
            thread_data[i].end = (i + 1) * portion;

        pthread_create(&threads[i],
                       NULL,
                       calculate_sum,
                       &thread_data[i]);
    }

    /* Wait for all threads */
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    multi_time = time_difference(start, end);

    pthread_mutex_destroy(&lock);

    /* Display Results */
    printf("\n========== RESULTS ==========\n");

    printf("Single-threaded Sum : %lld\n", single_sum);
    printf("Multithreaded Sum   : %lld\n", total_sum);

    printf("\nSingle-threaded Time : %f seconds\n",
           single_time);

    printf("Multithreaded Time   : %f seconds\n",
           multi_time);

    if (multi_time < single_time)
    {
        printf("\nMultithreading is faster.\n");
    }
    else
    {
        printf("\nSingle-threaded execution is faster.\n");
    }

    return 0;
}
