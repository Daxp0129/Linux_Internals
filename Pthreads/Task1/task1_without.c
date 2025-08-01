/* Without Mutex:
Threads run freely, possibly interfering.
Faster, but unreliable results.*/
 
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
 
#define NUM_THREADS 10
#define INCREMENTS 1000
 
int count = 0;
 
void *increment(void *arg){
        for(int i=0; i < INCREMENTS; i++){
                count++;
        }
        return NULL;
}
 
int main(){
        pthread_t threads[NUM_THREADS];
 
        for(int i = 0; i < NUM_THREADS; i++){
                pthread_create(&threads[i], NULL, increment, NULL);
        }
 
        for(int i = 0; i < NUM_THREADS; i++){
                pthread_join(threads[i],NULL);
        }
 
        printf("Final counter value without lock: %d \n",count);
        return 0;
}
