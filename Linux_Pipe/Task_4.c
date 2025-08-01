#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <assert.h>
 
void simple_pipe(const char* cmd1, char* const* argv1, const char* cmd2, char* const* argv2) {
    int pipefd[2];
    int status;
    pipe(pipefd);
    pid_t child1 = fork();

    if (child1 == 0) {
        // Child 1: echo foo -> terminal directly
        close(pipefd[0]); // Close both pipe ends (not using the pipe)
        close(pipefd[1]);
        dup2(STDOUT_FILENO, STDOUT_FILENO); // redundant, for clarity
        execvp(cmd1, argv1);
        exit(1);
    }
    pid_t child2 = fork();
    if (child2 == 0) {

        // Child 2: wc -c reads from the pipe (which has no input)

        dup2(pipefd[0], STDIN_FILENO); // Read from pipe
        close(pipefd[0]);
        close(pipefd[1]);
        execvp(cmd2, argv2);
        exit(1);
    }
 
    // Parent process closes both ends of the pipe and waits
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(child1, &status, 0);
    waitpid(child2, &status, 0);
}
 
int main() {
    char* const echo_args[] = {"echo", "foo", NULL};
    char* const wc_args[] = {"wc", "-c", NULL};
    simple_pipe("echo", echo_args, "wc", wc_args);
    return 0;

}
 
