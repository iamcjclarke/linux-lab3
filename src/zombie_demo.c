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
        // Child exits immediately
        printf("[child] exiting immediately\n");
        _exit(0);
    } else {
        // Parent sleeps before waiting
        printf("[parent] sleeping, child will be zombie\n");
        sleep(10);

        printf("[parent] now calling wait()\n");
        wait(NULL);
    }

    return 0;
}
