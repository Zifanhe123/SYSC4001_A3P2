// main.c - Part 2.a (no semaphores)

#include "common.h"
#include "shared.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s num_TAs\n", argv[0]);
        return EXIT_FAILURE;
    }

    int num_tas = atoi(argv[1]);
    if (num_tas < 2) {
        fprintf(stderr, "num_TAs must be >= 2\n");
        return EXIT_FAILURE;
    }

    // Create shared memory
    key_t key = ftok(".", 'R');
    if (key == -1) die("ftok");

    int shmid = shmget(key, sizeof(shared_data_t), IPC_CREAT | 0666);
    if (shmid == -1) die("shmget");

    shared_data_t *sh = (shared_data_t *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) die("shmat");

    // Initialize shared data in parent
    memset(sh, 0, sizeof(*sh));
    load_rubric(sh);
    load_exam_list(sh);
    load_exam(sh, 0);  // first exam

    // Fork TA processes
    for (int i = 0; i < num_tas; i++) {
        pid_t pid = fork();
        if (pid < 0) die("fork");
        if (pid == 0) {
            // Child
            shared_data_t *child_sh = (shared_data_t *)shmat(shmid, NULL, 0);
            if (child_sh == (void *)-1) die("shmat child");

            ta_process(child_sh, i + 1);

            shmdt(child_sh);
            exit(EXIT_SUCCESS);
        }
    }

    // Parent waits for all children
    for (int i = 0; i < num_tas; i++) {
        wait(NULL);
    }

    // Cleanup
    shmdt(sh);
    shmctl(shmid, IPC_RMID, NULL);

    printf("[PARENT] All TAs finished. Shared memory removed.\n");
    return 0;
}
