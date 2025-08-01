#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

void list_files(const char *dirname) {
    DIR *dir;
    struct dirent *entry;
    struct stat buf;
    char path[1024];

    dir = opendir(dirname);
    if (!dir) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "%s/%s", dirname, entry->d_name);

        if (lstat(path, &buf) == -1) {
            perror("lstat");
            continue;
        }

        printf("%s", entry->d_name);

        if (S_ISDIR(buf.st_mode))
            printf("/");
        else if (S_ISLNK(buf.st_mode))
            printf("@");
        else if (buf.st_mode & S_IXUSR)
            printf("*");

        printf("\n");
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    const char *target = ".";

    if (argc > 1) {
        target = argv[1];
    }

    list_files(target);
    return 0;
}

