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
        // Child: exit immediately so it becomes a zombie until parent waits
        printf("[child] exiting immediately (PID=%d, PPID=%d)\n", getpid(), getppid());
        _exit(0);
    }

    // Parent: sleep so child stays zombie for a bit
    printf("[parent] sleeping 10 seconds, child will be zombie (child PID=%d)\n", pid);
    sleep(30);

    printf("[parent] now calling wait()\n");
    waitpid(pid, NULL, 0);

    printf("[parent] reaped child, zombie should be gone\n");
    return 0;
}
