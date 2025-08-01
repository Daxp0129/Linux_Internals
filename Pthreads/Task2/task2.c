#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 5 


void* print_thread(void* arg) {
    int thread_id = *(int*)arg;
    printf("I am thread %d\n", thread_id);
    free(arg); 
    return NULL;
}
 
int main() {
    pthread_t threads[N];
    for (int i = 0; i < N; i++) {
        int* id = malloc(sizeof(int)); 
        
	*id = i;
       
	printf("Enter ID for thread %d: ", i);
        scanf("%d", id);  	


	 pthread_create(&threads[i], NULL, print_thread, id);
        
    }
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("I am the main thread\n");
    return 0;

}
 
