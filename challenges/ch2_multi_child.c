#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <num_children>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Number of children must be > 0\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            // Child
            printf("Child index %d (PID=%d)\n", i, getpid());
            _exit(i + 1);
        }
    }

    // Parent waits for all children
    int status;
    pid_t w;
    while ((w = wait(&status)) > 0) {
        if (WIFEXITED(status)) {
            printf("Parent collected child %d with status %d\n",
                   w, WEXITSTATUS(status));
        }
    }

    return 0;
}
