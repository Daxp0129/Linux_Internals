#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    char *c;
    int fd, sz, i;

    c = (char *) calloc(100, sizeof(char));  // allocate buffer
    if (!c) {
        perror("calloc");
        return 1;
    }

    fd = open("in1", O_RDONLY);
    if (fd < 0) {
        perror("open in1");
        exit(1);
    }

    // Initial read
    sz = read(fd, c, 10);
    printf("We have opened in1, and called read(%d, c, 10).\n", fd);
    printf("It returned that %d bytes were read.\n", sz);
    c[sz] = '\0';
    printf("Those bytes are as follows: %s\n", c);

    // Get current offset using SEEK_CUR
    i = lseek(fd, 0, SEEK_CUR);
    printf("lseek(%d, 0, SEEK_CUR) returns that the current offset of the file is %d\n\n", fd, i);

    // Seek back to start and read again
    lseek(fd, 0, SEEK_SET);
    printf("Now, we seek to the beginning and call read(%d, c, 10)\n", fd);
    sz = read(fd, c, 10);
    c[sz] = '\0';
    printf("The read returns the following bytes: %s\n", c);

    // Seek backwards by 6 bytes from current
    i = lseek(fd, -6, SEEK_CUR);
    printf("Now, we do lseek(%d, -6, SEEK_CUR). It returns %d\n", fd, i);
    printf("If we do read(%d, c, 10), we get the following bytes: ", fd);
    sz = read(fd, c, 10);
    c[sz] = '\0';
    printf("%s\n", c);

    // Invalid seek: -1 from start
    i = lseek(fd, -1, SEEK_SET);
    printf("Finally, we do lseek(%d, -1, SEEK_SET). This returns %d.\n", fd, i);
    printf("perror() tells us why: ");
    perror("lseek");

    close(fd);
    free(c);
    return 0;
}

