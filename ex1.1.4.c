#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// 1.1.4
int main(int argc, char **argv) {
    int tube[2];
    pipe(tube);
    int pid = fork();
    if (pid == 0) {
        dup2(tube[1], 1);
        close(tube[0]);
        close(tube[1]);
        execlp(argv[1], argv[1], NULL);
        exit(1);
    }
    dup2(tube[0], 0);
    close(tube[0]);
    close(tube[1]);
    execvp(argv[2], argv + 2);
    exit(1);
}