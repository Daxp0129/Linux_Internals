#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 10

int stack[SIZE];
int top = -1;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;

void* producer(void* arg)
{
    for (int i = 0; i < 10; ++i)
    {
        pthread_mutex_lock(&lock);
        while (top == SIZE - 1)
            pthread_cond_wait(&not_empty, &lock);

        stack[++top] = i;
        printf("Produced: %d\n", i);

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void* consumer(void* arg)
{
    for (int i = 0; i < 10; ++i)
    {
        pthread_mutex_lock(&lock);
        while (top == -1)
            pthread_cond_wait(&not_full, &lock);

        int item = stack[top--];
        printf("Consumed: %d\n", item);

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, producer, NULL);
    pthread_create(&t2, NULL, consumer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}

