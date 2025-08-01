#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("file.txt", O_WRONLY | O_CREAT, 0644);
/*    if (fd < 0) {
        perror("open");
        return 1;
    }
*/
    // Move the file offset 4095 bytes forward from the beginning
    if (lseek(fd, 4095, SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        return 1;
    }

    // Write a single byte at offset 4095, file becomes 4096 bytes
    if (write(fd, "X", 1) != 1) {
        perror("write");
        close(fd);
        return 1;
    }

    close(fd);
    printf("File 'file.txt' created with a 4KB hole.\n");
    return 0;
}

