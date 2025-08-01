#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>

#define MAXLINE 1024

int evaluate(char *expr) {
    int a, b;
    char op;
    sscanf(expr, "%d %c %d", &a, &op, &b);
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b != 0 ? a / b : 0;
        default: return 0;
    }
}

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <Port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(atoi(argv[1]));

    bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    listen(listenfd, 1);

    printf("Waiting for a client...\n");
    connfd = accept(listenfd, NULL, NULL);
    printf("Connected with client socket\n");

    while (1) {
        int n = read(connfd, buffer, MAXLINE - 1);
        if (n <= 0) break;
        buffer[n] = '\0';

        printf("Client sent: %s", buffer);
        int result = evaluate(buffer);
        snprintf(buffer, MAXLINE, "%d\n", result);
        write(connfd, buffer, strlen(buffer));
    }

    close(connfd);
    close(listenfd);
    return 0;
}

