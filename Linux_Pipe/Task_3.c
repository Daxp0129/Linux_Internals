#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
 
void simple_pipe(const char* cmd1, char* const* argv1, const char* cmd2, char* const* argv2) {
    int pipefd[2];
    pid_t child1, child2;
    int status;
 
    // Create pipe
    pipe(pipefd);
 
    // Fork for child1 (echo)
    if ((child1 = fork()) == 0) {
        // Redirect stdout to the write end of the pipe
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);  // Close unused read end
        execvp(cmd1, argv1);  // Execute echo
        exit(1);  // If exec fails
    }
 
    // Fork for child2 (wc -c)
    if ((child2 = fork()) == 0) {
        // Redirect stdin to the read end of the pipe
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[1]);  // Close unused write end
        execvp(cmd2, argv2);  // Execute wc -c
        exit(1);  // If exec fails
    }
 
    // Close both ends of the pipe in parent process
    close(pipefd[0]);
    close(pipefd[1]);
 
    // Wait for both child processes to finish
    waitpid(child1, &status, 0);
    waitpid(child2, &status, 0);
}
 
int main() {
    // Arguments for echo command (infinite loop)
    char* const ls_args[] = {"bash", "-c", "while true; do echo foo; done", NULL};
    // Arguments for wc command
    char* const grep_args[] = {"wc", "-c", NULL};
 
    simple_pipe("bash", ls_args, "wc", grep_args);  // Pipe between echo and wc
 
    return 0;
}
