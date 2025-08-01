#include <stdio.h>
#include <stdlib.h>
 
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <buffer_size>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
 
    int bufsize = atoi(argv[1]);
    if (bufsize <= 0) {
        fprintf(stderr, "Invalid buffer size.\n");
        exit(EXIT_FAILURE);
    }
 
    char *buffer = malloc(bufsize);
    if (buffer == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
 
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, bufsize, stdin)) > 0) {
        fwrite(buffer, 1, bytesRead, stdout);
    }
 
    free(buffer);
    return 0;
}
