#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5 

pthread_mutex_t lock;
pthread_cond_t cond;
int current = 1;

void* thread_func(void* arg) {
    int id = *(int*)arg;
    free(arg);

    while (1) {
        pthread_mutex_lock(&lock);
        while (id != current) {
            pthread_cond_wait(&cond, &lock);
        }

        
        printf("%d\n", id);
        fflush(stdout);
        sleep(1);  

        current = (current % N) + 1;
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    pthread_t threads[N];
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    for (int i = 0; i < N; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&threads[i], NULL, thread_func, id);
    }

   
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);  
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}

