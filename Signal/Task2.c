#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void my_handler(int sig) {
    printf("Enter signal handler %d\n", sig);
    sleep(3);
    printf("Leave signal handler %d\n", sig);
}

int main(int argc, char *argv[]) {
    struct sigaction sa;
    sa.sa_handler = my_handler;
    sa.sa_flags = SA_NODEFER;
    sigemptyset(&sa.sa_mask);

    
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    int delay = 10;
    while (delay != 0) {
        delay = sleep(delay); 
    }

    return 0;
}

