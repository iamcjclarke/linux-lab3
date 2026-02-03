#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t p1 = fork();
    if (p1 < 0) {
        perror("fork");
        return 1;
    }

    if (p1 == 0) {
        // First child: ls -> pipe write
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        execlp("ls", "ls", (char *)NULL);
        perror("execlp ls");
        _exit(1);
    }

    pid_t p2 = fork();
    if (p2 < 0) {
        perror("fork");
        return 1;
    }

    if (p2 == 0) {
        // Second child: grep -> pipe read
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);

        execlp("grep", "grep", ".c", (char *)NULL);
        perror("execlp grep");
        _exit(1);
    }

    // Parent closes pipe and waits
    close(fd[0]);
    close(fd[1]);

    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);

    return 0;
}
