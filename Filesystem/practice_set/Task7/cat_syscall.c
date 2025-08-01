#include <unistd.h>
#include <stdlib.h>

int main() {
    char buf[4096];
    ssize_t n;

    while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0) {
        write(STDOUT_FILENO, buf, n);
    }

    return 0;
}

