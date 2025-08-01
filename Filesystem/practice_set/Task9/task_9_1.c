#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>



void get_cpu_info() {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    if (!fp) return;

    char line[256];
    int cpu_count = 0;
    char model[256] = "";
    char cores[10] = "";

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "processor", 9) == 0)
            cpu_count++;
        else if (strncmp(line, "model name", 10) == 0 && model[0] == '\0')
            sscanf(line, "model name : %[^\n]", model);
        else if (strncmp(line, "cpu cores", 9) == 0 && cores[0] == '\0')
            sscanf(line, "cpu cores : %s", cores);
    }

    printf("1. CPUs: %d\n   Model: %s\n   Cores per CPU: %s\n", cpu_count, model, cores);
    fclose(fp);
}

void get_kernel_version() {
    FILE *fp = fopen("/proc/version", "r");
    if (!fp) return;

    char line[256];
    fgets(line, sizeof(line), fp);
    printf("2. Kernel Version: %s", line);
    fclose(fp);
}


void get_boot_time() {
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) return;

    char line[256];
    long uptime_sec = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "btime", 5) == 0) {
            sscanf(line, "btime %ld", &uptime_sec);
            break;
        }
    }

    fclose(fp);

    time_t bt = (time_t)uptime_sec;
    struct tm *btm = localtime(&bt);
    if (btm) {
        printf("3. Last boot time: %02d:%02d:%02d on %02d-%02d-%04d\n",
               btm->tm_hour, btm->tm_min, btm->tm_sec,
               btm->tm_mday, btm->tm_mon + 1, btm->tm_year + 1900);
    } else {
        printf("3. Last boot time: Unable to convert time\n");
    }
}

void get_load_average() {
    FILE *fp = fopen("/proc/loadavg", "r");
    if (!fp) return;

    float one, five, fifteen;
    fscanf(fp, "%f %f %f", &one, &five, &fifteen);
    printf("4. Load Average (15 min): %.2f\n", fifteen);
    fclose(fp);
}

void get_memory_info() {
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp) return;

    char line[256];
    long mem_total = 0, mem_free = 0, swap_total = 0, swap_free = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "MemTotal", 8) == 0)
            sscanf(line, "MemTotal: %ld kB", &mem_total);
        else if (strncmp(line, "MemAvailable", 12) == 0)
            sscanf(line, "MemAvailable: %ld kB", &mem_free);
        else if (strncmp(line, "SwapTotal", 9) == 0)
            sscanf(line, "SwapTotal: %ld kB", &swap_total);
        else if (strncmp(line, "SwapFree", 8) == 0)
            sscanf(line, "SwapFree: %ld kB", &swap_free);
    }

    fclose(fp);
    printf("5. Memory: Total = %ld kB, Free = %ld kB\n", mem_total, mem_free);
    printf("6. Swap: Total = %ld kB, Used = %ld kB\n", swap_total, swap_total - swap_free);
}

void get_swap_partitions() {
    FILE *fp = fopen("/proc/swaps", "r");
    if (!fp) return;

    char line[256];
    printf("7. Swap Partitions and Sizes:\n");
    fgets(line, sizeof(line), fp);  // skip header
    while (fgets(line, sizeof(line), fp)) {
        printf("   %s", line);
    }

    fclose(fp);
}

void get_cpu_times() {
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) return;

    char line[256];
    long user = 0, system = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "cpu ", 4) == 0) {
            sscanf(line, "cpu %ld %*ld %ld", &user, &system);
            break;
        }
    }

    fclose(fp);
    printf("8. CPU Time: User Mode = %ld, Kernel Mode = %ld (in jiffies)\n", user, system);
}

void get_context_switches_and_interrupts() {
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) return;

    char line[256];
    long ctxt = 0, intr = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "ctxt", 4) == 0)
            sscanf(line, "ctxt %ld", &ctxt);
        else if (strncmp(line, "intr", 4) == 0)
            sscanf(line, "intr %ld", &intr);
    }

    fclose(fp);
    printf("9. Context Switches: %ld\n", ctxt);
    printf("10. Interrupts: %ld\n", intr);
}

int main() {
    get_cpu_info();
    get_kernel_version();
    get_boot_time();
    get_load_average();
    get_memory_info();
    get_swap_partitions();
    get_cpu_times();
    get_context_switches_and_interrupts();
    return 0;
}

