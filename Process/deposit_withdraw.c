#include <pthread.h>

extern int money;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

void deposit(int amount)
{
    pthread_mutex_lock(&m);
    money += amount;
    pthread_cond_broadcast(&cv); // Wake up any waiting withdrawers
    pthread_mutex_unlock(&m);
}

void withdraw(int amount)
{
    pthread_mutex_lock(&m);

    while (money < amount)
    {
        pthread_cond_wait(&cv, &m);
    }

    money -= amount;

    pthread_mutex_unlock(&m);
}

