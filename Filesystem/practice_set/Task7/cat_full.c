#include <stdio.h>
#include <stdlib.h>
#define BUF_SIZE 4096
 
void print_file(FILE *fp) {
    char buffer[BUF_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, BUF_SIZE, fp)) > 0) {
        fwrite(buffer, 1, bytes_read, stdout);
    }
}
 
int main(int argc, char *argv[]) {

    // Case 1: No file arguments — read from standard input
    if (argc == 1) {
        print_file(stdin);
    } else {

        // Case 2: Read from each file passed as argument
        for (int i = 1; i < argc; i++) {
            FILE *fp = fopen(argv[i], "r");
            if (!fp) {
                fprintf(stderr, "cat: cannot open file '%s'\n", argv[i]);
                continue; 
            }
            print_file(fp);
        }
    }
    return 0;
}
 
