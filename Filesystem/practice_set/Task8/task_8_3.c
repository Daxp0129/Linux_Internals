#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

long long get_total_size(const char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char fullpath[1024];
    long long total = 0;

    dir = opendir(path);
    if (!dir) {
        perror(path);
        return 0;
    }

    while ((entry = readdir(dir)) != NULL) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);

        if (stat(fullpath, &st) == -1) {
            perror(fullpath);
            continue;
        }

        // Skip symbolic links
        if (S_ISLNK(st.st_mode))
            continue;

        if (S_ISREG(st.st_mode))
            total += st.st_size;

        if (S_ISDIR(st.st_mode))
            total += get_total_size(fullpath);  // Recursive call
    }

    closedir(dir);
    return total;
}

int main() {
    long long total_bytes = get_total_size(".");
    printf("Total file size: %lld bytes\n", total_bytes);
    return 0;
}

