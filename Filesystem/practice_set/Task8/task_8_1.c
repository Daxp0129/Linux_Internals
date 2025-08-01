#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
 
// Structure to hold file info
typedef struct {
    char name[256];
    off_t size;
} FileInfo;
 
// Comparison function for sorting by name
int compare_by_name(const void *a, const void *b) {
    return strcmp(((FileInfo *)a)->name, ((FileInfo *)b)->name);
}
 
// Comparison function for sorting by size
int compare_by_size(const void *a, const void *b) {
    off_t sizeA = ((FileInfo *)a)->size;
    off_t sizeB = ((FileInfo *)b)->size;
    return (sizeA > sizeB) - (sizeA < sizeB); // safe way to compare
}
 
int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
 
    FileInfo files[1024];  // assume max 1024 files
    int count = 0;
 
    dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }
 
    while ((entry = readdir(dir)) != NULL) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
 
        if (stat(entry->d_name, &file_stat) == -1) {
            perror("stat");
            continue;
        }
 
        strncpy(files[count].name, entry->d_name, sizeof(files[count].name) - 1);
        files[count].size = file_stat.st_size;
        count++;
    }
 
    closedir(dir);
 
    // Sort files (by name or size)
    // qsort(files, count, sizeof(FileInfo), compare_by_name);
    qsort(files, count, sizeof(FileInfo), compare_by_size);  // you can switch the comparator
 
    for (int i = 0; i < count; i++) {
        printf("%-30s %10ld bytes\n", files[i].name, files[i].size);
    }
 
    return 0;
}
