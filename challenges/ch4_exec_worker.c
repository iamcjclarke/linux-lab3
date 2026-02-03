#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Child: exec worker with args and env
        char *envp[] = { "MYVAR=hello", NULL };
        char *argv[] = { "./worker", "arg1", "arg2", NULL };

        execve("./worker", argv, envp);
        perror("execve");
        _exit(1);
    } else {
        waitpid(pid, NULL, 0);
        printf("Parent: worker finished\n");
    }

    return 0;
}

