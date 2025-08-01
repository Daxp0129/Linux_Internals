#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <errno.h>

#define MAXLINE 1024
#define MAX_CLIENTS  FD_SETSIZE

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

int main(int argc, char *argv[]) {
    int listenfd, connfd, sockfd, maxfd, maxi, i, nready, client[MAX_CLIENTS];
    ssize_t n;
    fd_set allset, rset;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <Port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(atoi(argv[1]));

    bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr));
    listen(listenfd, 10);

    maxfd = listenfd;
    maxi = -1;
    for (i = 0; i < MAX_CLIENTS; i++) client[i] = -1;

    FD_ZERO(&allset);
    FD_SET(listenfd, &allset);

    printf("Server listening on port %s...\n", argv[1]);

    while (1) {
        rset = allset;
        nready = select(maxfd + 1, &rset, NULL, NULL, NULL);

        if (FD_ISSET(listenfd, &rset)) {
            connfd = accept(listenfd, NULL, NULL);
            printf("New client connected: socket %d\n", connfd);

            for (i = 0; i < MAX_CLIENTS; i++) {
                if (client[i] < 0) {
                    client[i] = connfd;
                    break;
                }
            }

            if (i == MAX_CLIENTS) {
                fprintf(stderr, "Too many clients\n");
                close(connfd);
            } else {
                FD_SET(connfd, &allset);
                if (connfd > maxfd) maxfd = connfd;
                if (i > maxi) maxi = i;
            }

            if (--nready <= 0) continue;
        }

        for (i = 0; i <= maxi; i++) {
            if ((sockfd = client[i]) < 0) continue;

            if (FD_ISSET(sockfd, &rset)) {
                if ((n = read(sockfd, buffer, MAXLINE)) == 0) {
                    printf("Client socket %d closed\n", sockfd);
                    close(sockfd);
                    FD_CLR(sockfd, &allset);
                    client[i] = -1;
                } else {
                    buffer[n] = '\0';
                    printf("Client socket %d sent: %s", sockfd, buffer);
                    int result = evaluate(buffer);
                    snprintf(buffer, MAXLINE, "%d\n", result);
                    write(sockfd, buffer, strlen(buffer));
                }

                if (--nready <= 0) break;
            }
        }
    }

    return 0;
}

