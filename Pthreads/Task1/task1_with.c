/* With Mutex:
Threads wait their turn to update the counter.
Ensures data integrity.
Slightly slower but safe */
 
#include<stdio.h>
#include<pthread.h>
 
#define NUM_THREADS 10
#define INCREMENTS 1000
 
int counter = 0;
pthread_mutex_t lock;
 
void *increment(void *arg){
        for(int i = 0; i < INCREMENTS; i++){
                pthread_mutex_lock(&lock);
                counter++;
                pthread_mutex_unlock(&lock);
        }
        return NULL;
}
 
int main(){
        pthread_t thread[NUM_THREADS];
        pthread_mutex_init(&lock, NULL);
 
        counter = 0;
 
        for(int i = 0; i < NUM_THREADS; i++){
                pthread_create(&thread[i], NULL, increment, NULL);
        }
 
        for(int i = 0; i < NUM_THREADS; i++){
                pthread_join(thread[i], NULL);
        }
 
        printf("Final counter value with lock: %d \n",counter);
        pthread_mutex_destroy(&lock);
        return 0;
}
