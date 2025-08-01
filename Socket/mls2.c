#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/wait.h>

#define MAXLINE 1024

int evaluate(char *expr) {
    int a, b;
    char op;
    if (sscanf(expr, "%d %c %d", &a, &op, &b) != 3) return 0;

    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0;
        default: return 0;
    }
}

void handle_sigchld(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <Port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    signal(SIGCHLD, handle_sigchld);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(atoi(argv[1]));

    if (bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listenfd, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("MLS2 server listening on port %s...\n", argv[1]);

    while (1) {
        connfd = accept(listenfd, NULL, NULL);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            close(connfd);
            continue;
        }

        if (pid == 0) {
            // Child process
            close(listenfd);
            printf("Connected with client socket %d\n", connfd);

            while (1) {
                ssize_t n = read(connfd, buffer, MAXLINE - 1);
                if (n <= 0) break;
                buffer[n] = '\0';

                printf("Client socket %d sent: %s", connfd, buffer);
                int result = evaluate(buffer);
                snprintf(buffer, MAXLINE, "%d\n", result);
                write(connfd, buffer, strlen(buffer));
            }

            printf("Closing connection with client socket %d\n", connfd);
            close(connfd);
            exit(0);
        } else {
            // Parent process
            close(connfd);
        }
    }

    close(listenfd);
    return 0;
}

