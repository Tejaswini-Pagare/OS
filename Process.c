#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void printArray(int arr[], int n) {
    printf("Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {

    int n;
    printf("Enter the size of array: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter the elements of array: ");
    for(int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    pid_t pid = fork();

    if(pid == 0) {
        // Child Process → Descending Sort
        printf("\n--- Child Process ---\n");
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());

        for(int i = 0; i < n-1; i++) {
            for(int j = 0; j < n-i-1; j++) {
                if(arr[j] < arr[j+1]) {
                    int temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
            }
        }

        printArray(arr, n);
    }

    else if(pid > 0) {
        // Parent waits for child
        wait(NULL);

        // Parent Process → Ascending Sort
        printf("\n--- Parent Process ---\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);

        for(int i = 0; i < n-1; i++) {
            for(int j = 0; j < n-i-1; j++) {
                if(arr[j] > arr[j+1]) {
                    int temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
            }
        }

        printArray(arr, n);
    }

    else {
        printf("Fork failed\n");
    }

    return 0;
}