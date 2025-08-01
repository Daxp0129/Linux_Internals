#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define QUEUE_CAPACITY 10
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define ITEMS_PER_PRODUCER 20

typedef struct {
    int buffer[QUEUE_CAPACITY];
    int front;
    int rear;
    int size;

    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} pc_queue_t;

void pc_queue_init(pc_queue_t* q)
{
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_full, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

void enqueue(pc_queue_t* q, int item)
{
    pthread_mutex_lock(&q->mutex);

    while (q->size == QUEUE_CAPACITY)
    {
        pthread_cond_wait(&q->not_full, &q->mutex);
    }

    q->buffer[q->rear] = item;
    q->rear = (q->rear + 1) % QUEUE_CAPACITY;
    q->size++;

    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

int dequeue(pc_queue_t* q)
{
    pthread_mutex_lock(&q->mutex);

    while (q->size == 0)
    {
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }

    int item = q->buffer[q->front];
    q->front = (q->front + 1) % QUEUE_CAPACITY;
    q->size--;

    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);

    return item;
}

void pc_queue_destroy(pc_queue_t* q)
{
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->not_full);
    pthread_cond_destroy(&q->not_empty);
}

// Producer thread function
void* producer(void* arg)
{
    pc_queue_t* q = (pc_queue_t*)arg;
    for (int i = 0; i < ITEMS_PER_PRODUCER; i++)
    {
        int item = i;
        enqueue(q, item);
        printf("Produced: %d\n", item);
        usleep(10000); // Sleep to simulate work
    }
    return NULL;
}

// Consumer thread function
void* consumer(void* arg)
{
    pc_queue_t* q = (pc_queue_t*)arg;
    for (int i = 0; i < (ITEMS_PER_PRODUCER * NUM_PRODUCERS) / NUM_CONSUMERS; i++)
    {
        int item = dequeue(q);
        printf("Consumed: %d\n", item);
        usleep(15000); // Sleep to simulate work
    }
    return NULL;
}

int main()
{
    pc_queue_t queue;
    pc_queue_init(&queue);

    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];

    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pthread_create(&producers[i], NULL, producer, &queue);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        pthread_create(&consumers[i], NULL, consumer, &queue);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pthread_join(producers[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        pthread_join(consumers[i], NULL);
    }

    pc_queue_destroy(&queue);
    return 0;
}

