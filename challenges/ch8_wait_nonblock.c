#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pids[3];

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            sleep(i + 1);
            printf("Child %d (PID=%d) exiting after %d seconds\n",
                   i, getpid(), i + 1);
            _exit(0);
        }

        pids[i] = pid;
    }

    int finished = 0;
    int status;

    while (finished < 3) {
        pid_t w = waitpid(-1, &status, WNOHANG);
        if (w > 0) {
            printf("Parent: child %d finished\n", w);
            finished++;
        } else {
            // No child finished yet
            usleep(100000); // 100ms
        }
    }

    return 0;
}
