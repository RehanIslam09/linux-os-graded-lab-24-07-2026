#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define NUM_CHILDREN 3

int main() {
    pid_t pids[NUM_CHILDREN];

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            printf("Child %d started with PID %d\n", i + 1, getpid());

            if (i == 2) {
                printf("Child %d simulating unresponsive process...\n", i + 1);
                sleep(30);
            } else {
                sleep(2 + i);
                printf("Child %d completed normally.\n", i + 1);
            }

            exit(EXIT_SUCCESS);
        }

        pids[i] = pid;
    }

    sleep(5);

    for (int i = 0; i < NUM_CHILDREN; i++) {
        int status;

        pid_t result = waitpid(pids[i], &status, WNOHANG);

        if (result == 0) {
            printf("Child PID %d is still running. Sending SIGTERM.\n",
                   pids[i]);

            kill(pids[i], SIGTERM);

            sleep(1);

            result = waitpid(pids[i], &status, WNOHANG);

            if (result == 0) {
                printf("Child PID %d did not terminate. Sending SIGKILL.\n",
                       pids[i]);

                kill(pids[i], SIGKILL);
                waitpid(pids[i], &status, 0);
            }
        } else if (result > 0) {
            printf("Child PID %d was collected successfully.\n",
                   pids[i]);
        } else {
            perror("waitpid");
        }
    }

    printf("All child processes have been handled.\n");

    return 0;
}