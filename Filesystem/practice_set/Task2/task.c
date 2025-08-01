#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int src_fd, dest_fd, nread;
    char buf[BUF_SIZE];




    src_fd = open(argv[1], O_RDONLY);
    dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);

    while ((nread = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(dest_fd, buf, nread) != nread) {
            perror("Error writing to destination file");
            close(src_fd);
            close(dest_fd);
            exit(1);
        }
    }
    
    
    close(src_fd);
    close(dest_fd);
    return 0;
}

