#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_PAGES 1000  
#define MAX_FRAMES 100 
 
int main(int argc, char *argv[])
{
        if (argc != 5)
        {
                fprintf(stderr, "Usage: %s <logical_pages> <frames> <swap_blocks> <input_file>\n", argv[0]);
                return 1;
        }
        int logical_pages = atoi(argv[1]);
        int frame_count = atoi(argv[2]);
        int swap_blocks = atoi(argv[3]);
        const char *filename = argv[4];
        if (logical_pages > MAX_PAGES || frame_count > MAX_FRAMES)
        {
                fprintf(stderr, "Increase MAX_PAGES or MAX_FRAMES if needed.\n");
                return 1;
        }
        int memory[MAX_FRAMES];        // Page numbers in physical memory
        int in_memory[MAX_PAGES];      // 0 or 1: is the page in memory
        int front = 0, rear = 0, size = 0; 
        int page_faults = 0;
        // Initialize memory
        for (int i = 0; i < frame_count; i++) memory[i] = -1;
        for (int i = 0; i < logical_pages; i++) in_memory[i] = 0;
        FILE *file = fopen(filename, "r");
        if (!file)
        {
                perror("Error opening file");
                return 1;
        }
        int page;
        while (fscanf(file, "%d", &page) == 1)
        {
                if (page >= logical_pages || page <= 0)
                {
                        continue; 
                }
                if (!in_memory[page])
                {
                        // Page fault
                        page_faults++;
                        if (size < frame_count)
                        {
                                // Still space in memory
                                memory[rear] = page;
                                in_memory[page] = 1;
                                rear = (rear + 1) % frame_count;
                                size++;
                        }
                        else
                        {
                                // Memory full → remove oldest (FIFO)
                                int victim = memory[front];
                                in_memory[victim] = 0;
                                memory[front] = page;
                                in_memory[page] = 1;
                                front = (front + 1) % frame_count;
                        }
                }
        }
        fclose(file);
        printf("Total page faults (FIFO) with %d frames: %d\n", frame_count, page_faults);
} 
