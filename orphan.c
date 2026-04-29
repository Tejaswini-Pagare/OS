#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        sleep(5);  // wait so parent exits first

        printf("\nChild Process\n");
        printf("Child PID: %d\n", getpid());
        printf("New Parent PID: %d\n", getppid());
    } 
    else if (pid > 0) {
        // Parent process
        printf("Parent Process (PID: %d) exiting...\n", getpid());
    } 
    else {
        printf("Fork failed\n");
    }

    return 0;
}