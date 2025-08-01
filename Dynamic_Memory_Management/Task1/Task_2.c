#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

int main() {
    printf("Process ID: %d\n", getpid());

    size_t size = getpagesize();
    void *addr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);


    printf("Anonymous memory mapped at: %p\n", addr);
    getchar(); 

    munmap(addr, size);
    return 0;
}

