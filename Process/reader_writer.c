#include <pthread.h>

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t readers_ok;
    pthread_cond_t writers_ok;

    int readers_active;
    int writers_active;

    int readers_waiting;
    int writers_waiting;
} rw_lock_t;

void rw_lock_init(rw_lock_t* lck)
{
    pthread_mutex_init(&lck->mutex, NULL);
    pthread_cond_init(&lck->readers_ok, NULL);
    pthread_cond_init(&lck->writers_ok, NULL);

    lck->readers_active = 0;
    lck->writers_active = 0;
    lck->readers_waiting = 0;
    lck->writers_waiting = 0;
}

void reader_lock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->readers_waiting++;

    while (lck->writers_active > 0 || lck->writers_waiting > 0)
    {
        pthread_cond_wait(&lck->readers_ok, &lck->mutex);
    }

    lck->readers_waiting--;
    lck->readers_active++;

    pthread_mutex_unlock(&lck->mutex);
}

void reader_unlock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->readers_active--;

    if (lck->readers_active == 0 && lck->writers_waiting > 0)
    {
        pthread_cond_signal(&lck->writers_ok);
    }

    pthread_mutex_unlock(&lck->mutex);
}

void writer_lock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->writers_waiting++;

    while (lck->writers_active > 0 || lck->readers_active > 0)
    {
        pthread_cond_wait(&lck->writers_ok, &lck->mutex);
    }

    lck->writers_waiting--;
    lck->writers_active = 1;

    pthread_mutex_unlock(&lck->mutex);
}

void writer_unlock(rw_lock_t* lck)
#include <pthread.h>

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t readers_ok;
    pthread_cond_t writers_ok;

    int readers_active;
    int writers_active;

    int readers_waiting;
    int writers_waiting;
} rw_lock_t;

void rw_lock_init(rw_lock_t* lck)
{
    pthread_mutex_init(&lck->mutex, NULL);
    pthread_cond_init(&lck->readers_ok, NULL);
    pthread_cond_init(&lck->writers_ok, NULL);

    lck->readers_active = 0;
    lck->writers_active = 0;
    lck->readers_waiting = 0;
    lck->writers_waiting = 0;
}

void reader_lock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->readers_waiting++;

    while (lck->writers_active > 0 || lck->writers_waiting > 0)
    {
        pthread_cond_wait(&lck->readers_ok, &lck->mutex);
    }

    lck->readers_waiting--;
    lck->readers_active++;

    pthread_mutex_unlock(&lck->mutex);
}

void reader_unlock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->readers_active--;

    if (lck->readers_active == 0 && lck->writers_waiting > 0)
    {
        pthread_cond_signal(&lck->writers_ok);
    }

    pthread_mutex_unlock(&lck->mutex);
}

void writer_lock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->writers_waiting++;

    while (lck->writers_active > 0 || lck->readers_active > 0)
    {
        pthread_cond_wait(&lck->writers_ok, &lck->mutex);
    }

    lck->writers_waiting--;
    lck->writers_active = 1;

    pthread_mutex_unlock(&lck->mutex);
}

void writer_unlock(rw_lock_t* lck)
{
    pthread_mutex_lock(&lck->mutex);

    lck->writers_active = 0;

    if (lck->writers_waiting > 0)
    {
        pthread_cond_signal(&lck->writers_ok);
    }
    else
    {
        pthread_cond_broadcast(&lck->readers_ok);
    }

    pthread_mutex_unlock(&lck->mutex);
}
{
    pthread_mutex_lock(&lck->mutex);

    lck->writers_active = 0;

    if (lck->writers_waiting > 0)
    {
        pthread_cond_signal(&lck->writers_ok);
    }
    else
    {
        pthread_cond_broadcast(&lck->readers_ok);
    }

    pthread_mutex_unlock(&lck->mutex);
}

