#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VALUE 100

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

unsigned int value = 0;

void add(unsigned int n)
{
    pthread_mutex_lock(&mutex);

    while (value + n > MAX_VALUE)
    {
        pthread_cond_wait(&cond, &mutex);
    }

    value += n;
    printf("Added %u, new value = %u\n", n, value);

    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);
}

void subtract(unsigned int n)
{
    pthread_mutex_lock(&mutex);

    // Assuming value never goes below 0
    while (value < n)
    {
        pthread_cond_wait(&cond, &mutex);
    }

    value -= n;
    printf("Subtracted %u, new value = %u\n", n, value);

    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);
}

void* adder_thread(void* arg)
{
    for (int i = 0; i < 10; i++)
    {
        add(15);
        usleep(100000); // 0.1s
    }
    return NULL;
}

void* subtractor_thread(void* arg)
{
    for (int i = 0; i < 10; i++)
    {
        subtract(10);
        usleep(150000); // 0.15s
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, adder_thread, NULL);
    pthread_create(&t2, NULL, subtractor_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}

