#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

typedef struct {
    pid_t pid;
    int task_index;   // index into tasks[]
} worker_slot;

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s M task1 [task2 ...]\n", prog);
    fprintf(stderr, "Example: %s 3 file1 file2 file3 file4\n", prog);
}

static int parse_int(const char *s) {
    char *end = NULL;
    long v = strtol(s, &end, 10);
    if (!s[0] || (end && *end != '\0')) return -1;
    if (v <= 0 || v > 1024) return -1;
    return (int)v;
}

static pid_t spawn_worker(const char *task, int task_index) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        // Child: do the "task"
        // Here: run cat <task> (replaceable with your own worker logic)
        printf("[worker start] pid=%d task_index=%d task=%s\n",
               getpid(), task_index, task);
        fflush(stdout);

        execlp("cat", "cat", task, (char*)NULL);

        // If exec returns, it failed
        fprintf(stderr, "[worker error] pid=%d task=%s execlp failed: %s\n",
                getpid(), task, strerror(errno));
        _exit(127);
    }

    // Parent returns child's pid
    return pid;
}

static int find_free_slot(worker_slot *slots, int m) {
    for (int i = 0; i < m; i++) {
        if (slots[i].pid == 0) return i;
    }
    return -1;
}

static int find_slot_by_pid(worker_slot *slots, int m, pid_t pid) {
    for (int i = 0; i < m; i++) {
        if (slots[i].pid == pid) return i;
    }
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        usage(argv[0]);
        return 1;
    }

    int M = parse_int(argv[1]);
    if (M <= 0) {
        fprintf(stderr, "Invalid M: %s\n", argv[1]);
        usage(argv[0]);
        return 1;
    }

    char **tasks = &argv[2];
    int num_tasks = argc - 2;

    worker_slot *slots = calloc(M, sizeof(worker_slot));
    if (!slots) {
        perror("calloc");
        return 1;
    }

    int next_task = 0;
    int running = 0;
    int finished = 0;

    // Spawn initial wave up to M
    while (next_task < num_tasks && running < M) {
        int slot = find_free_slot(slots, M);
        if (slot < 0) break;

        pid_t pid = spawn_worker(tasks[next_task], next_task);
        if (pid < 0) {
            free(slots);
            return 1;
        }

        slots[slot].pid = pid;
        slots[slot].task_index = next_task;

        printf("[parent] spawned pid=%d for task_index=%d (%s)\n",
               pid, next_task, tasks[next_task]);

        running++;
        next_task++;
    }

    // Main loop: as workers finish, spawn more until done
    while (finished < num_tasks) {
        int status;
        pid_t done = waitpid(-1, &status, 0);  // block until any child finishes
        if (done < 0) {
            if (errno == EINTR) continue;
            perror("waitpid");
            break;
        }

        int slot = find_slot_by_pid(slots, M, done);
        int ti = (slot >= 0) ? slots[slot].task_index : -1;

        if (WIFEXITED(status)) {
            printf("[parent] pid=%d finished task_index=%d exit=%d\n",
                   done, ti, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("[parent] pid=%d finished task_index=%d signal=%d\n",
                   done, ti, WTERMSIG(status));
        } else {
            printf("[parent] pid=%d finished task_index=%d (other)\n",
                   done, ti);
        }

        // Free the slot
        if (slot >= 0) slots[slot].pid = 0;

        running--;
        finished++;

        // Spawn next task if any remain
        if (next_task < num_tasks) {
            int free_slot = find_free_slot(slots, M);
            if (free_slot >= 0) {
                pid_t pid = spawn_worker(tasks[next_task], next_task);
                if (pid < 0) {
                    free(slots);
                    return 1;
                }

                slots[free_slot].pid = pid;
                slots[free_slot].task_index = next_task;

                printf("[parent] spawned pid=%d for task_index=%d (%s)\n",
                       pid, next_task, tasks[next_task]);

                running++;
                next_task++;
            }
        }
    }

    free(slots);
    return 0;
}
