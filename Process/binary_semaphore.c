#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

sem_t sem;
pthread_t owner;
pthread_mutex_t internal_lock = PTHREAD_MUTEX_INITIALIZER;

void lock()
{
    sem_wait(&sem);

    // Save the current thread as the owner
    pthread_mutex_lock(&internal_lock);
    owner = pthread_self();
    pthread_mutex_unlock(&internal_lock);
}

void unlock()
{
    // Ensure only the owning thread can unlock
    pthread_mutex_lock(&internal_lock);
    assert(pthread_equal(pthread_self(), owner) && "Only the owner can unlock!");
    pthread_mutex_unlock(&internal_lock);

    sem_post(&sem);
}


int main()
{
    sem_init(&sem, 0, 1); // Binary semaphore

    lock();
    printf("Critical section\n");
    unlock();

    sem_destroy(&sem);
    return 0;
}

