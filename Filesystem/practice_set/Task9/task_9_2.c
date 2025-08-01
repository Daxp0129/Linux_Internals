#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void get_cmdline(const char *pid) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%s/cmdline", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) return;

    printf("1. Command Line: ");
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\0') putchar(' ');
        else putchar(ch);
    }
    putchar('\n');
    fclose(fp);
}

void get_schedstat(const char *pid) {
    char path[256], line[256];
    snprintf(path, sizeof(path), "/proc/%s/schedstat", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) return;

    fgets(line, sizeof(line), fp);
    unsigned long long running_time, waiting_time;
    sscanf(line, "%llu %llu", &running_time, &waiting_time);
    printf("2. Running Time: %llu ns, Waiting Time: %llu ns\n", running_time, waiting_time);
    fclose(fp);
}

void get_stat_times(const char *pid) {
    char path[256], line[1024];
    snprintf(path, sizeof(path), "/proc/%s/stat", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) return;

    fgets(line, sizeof(line), fp);
    char comm[100];
    long utime, stime;
    sscanf(line, "%*d %s %*c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %ld %ld", comm, &utime, &stime);
    printf("3. User Mode Time: %ld, Kernel Mode Time: %ld (in clock ticks)\n", utime, stime);
    fclose(fp);
}

void get_environ(const char *pid) {
    char path[256];
    snprintf(path, sizeof(path), "/proc/%s/environ", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) return;

    printf("4. Environment Variables:\n");
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\0') putchar('\n');
        else putchar(ch);
    }
    fclose(fp);
}

void get_maps(const char *pid) {
    char path[256], line[512];
    snprintf(path, sizeof(path), "/proc/%s/maps", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) return;

    printf("5. Address Space (Memory Map):\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("   %s", line);
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
        return 1;
    }

    const char *pid = argv[1];
    get_cmdline(pid);
    get_schedstat(pid);
    get_stat_times(pid);
    get_environ(pid);
    get_maps(pid);

    return 0;
}

