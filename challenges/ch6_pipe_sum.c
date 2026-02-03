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

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Child: read integers and sum them
        close(fd[1]);

        int sum = 0;
        int x;
        while (read(fd[0], &x, sizeof(int)) > 0) {
            sum += x;
        }

        close(fd[0]);
        printf("Sum = %d\n", sum);
        _exit(0);
    } else {
        // Parent: write integers
        close(fd[0]);

        int nums[] = {1, 2, 3, 4, 5};
        for (int i = 0; i < 5; i++) {
            write(fd[1], &nums[i], sizeof(int));
        }

        close(fd[1]);
        waitpid(pid, NULL, 0);
    }

    return 0;
}
