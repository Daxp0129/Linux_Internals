#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sig;
    struct sigaction sa;

    sa.sa_handler = SIG_IGN;     
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    for (sig = 1; sig < NSIG; sig++) {
        if (sig == SIGKILL || sig == SIGSTOP)
            continue;

        if (sigaction(sig, &sa, NULL) == -1) {
            // Optional: print error if you want
            // perror("sigaction");
        }
    }

    printf("Ignoring (almost) all signals for 30 seconds...\n");
    int delay = 30;
    while (delay != 0) {
        delay = sleep(delay);
    }

    printf("Done.\n");
    return 0;
}

