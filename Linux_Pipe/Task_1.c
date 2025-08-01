#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
#include<assert.h>
 
void simple_pipe(const char* cmd1, char* const* argv1, const char* cmd2, char* const* argv2) {
    int32_t pipefd[2];
    pipe(pipefd);
//pipefd[0] = read, pipefd[1] = write
    pid_t child1 = fork();
    //printf("child1 = %d \n", child1);
    if (child1 == 0) {
        dup2(pipefd[1], STDOUT_FILENO);         // Redirect stdout to write end of pipe
        close(pipefd[1]);                       // Close after dup
        execvp(cmd1, argv1);
        exit(1);
    }

    assert(child1 > 0);
    close(pipefd[1]); // Close write end (only read needed now)
    pid_t child2 = fork();

    if (child2 == 0) {
        dup2(pipefd[0], STDIN_FILENO);          // Redirect stdin to read end of pipe
        execvp(cmd2, argv2);
        exit(1);
    }
    assert(child2 > 0);
    close(pipefd[0]);
}
 
int main() {
    char* const ls_args[] = {"ls", "-l", NULL};
    char* const grep_args[] = {"grep", "txt", NULL};
    simple_pipe("ls", ls_args, "grep", grep_args);
    return 0;

}
 
