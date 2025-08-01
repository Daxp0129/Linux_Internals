#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
 
int main(int argc, char **argv){
    if(argc < 2){
        fprintf(stderr, "Usage: %s <buffer_size>\n", argv[0]);
        exit(1);
    }
 
    int bufsize = atoi(argv[1]);
    char *c = malloc(bufsize);
    int i;
 
    while((i = read(0, c, bufsize)) > 0){
        write(1, c, i);
    }
 
    free(c);
    return 0;
}
