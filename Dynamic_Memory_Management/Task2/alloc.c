#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <stdint.h>
#include "alloc.h"

#define PAGE_SIZE 4096
#define ALIGNMENT 8
#define MAX_BLOCKS 512  

typedef struct {
    uintptr_t start; 
    int size;
    int free;
} Block;

static void* base_ptr = NULL;       
static Block blocks[MAX_BLOCKS];  
static int block_count = 0;

int init_alloc() {
    base_ptr = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (base_ptr == MAP_FAILED) {
        return 1;
    }

    // Initially, one big free block of 4KB
    blocks[0].start = 0;
    blocks[0].size = PAGE_SIZE;
    blocks[0].free = 1;
    block_count = 1;

    return 0;
}

int cleanup() {
    if (munmap(base_ptr, PAGE_SIZE) != 0) {
        return 1;
    }
    base_ptr = NULL;
    block_count = 0;
    return 0;
}

char* alloc(int size) {
    if (size <= 0 || size % ALIGNMENT != 0) {
        return NULL;
    }

    for (int i = 0; i < block_count; ++i) {
        if (blocks[i].free && blocks[i].size >= size) {
            if (blocks[i].size > size) {
                // Split block
                for (int j = block_count; j > i; --j) {
                    blocks[j] = blocks[j - 1];
                }
                blocks[i + 1].start = blocks[i].start + size;
                blocks[i + 1].size = blocks[i].size - size;
                blocks[i + 1].free = 1;
                blocks[i].size = size;
                block_count++;
            }
            blocks[i].free = 0;
            return (char*)base_ptr + blocks[i].start;
        }
    }

    return NULL;
}

void dealloc(char* ptr) {
    if (!ptr || ptr < (char*)base_ptr || ptr >= (char*)base_ptr + PAGE_SIZE) {
        return;
    }

    uintptr_t offset = (uintptr_t)(ptr - (char*)base_ptr);

    // Mark block as free
    for (int i = 0; i < block_count; ++i) {
        if (blocks[i].start == offset) {
            blocks[i].free = 1;

            // Merge with next
            while (i + 1 < block_count && blocks[i + 1].free &&
                   blocks[i].start + blocks[i].size == blocks[i + 1].start) {
                blocks[i].size += blocks[i + 1].size;
                for (int j = i + 1; j < block_count - 1; ++j) {
                    blocks[j] = blocks[j + 1];
                }
                block_count--;
            }

            // Merge with previous
            if (i > 0 && blocks[i - 1].free &&
                blocks[i - 1].start + blocks[i - 1].size == blocks[i].start) {
                blocks[i - 1].size += blocks[i].size;
                for (int j = i; j < block_count - 1; ++j) {
                    blocks[j] = blocks[j + 1];
                }
                block_count--;
            }

            return;
        }
    }
}

