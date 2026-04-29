#include <stdio.h>
#include <limits.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input
    for(int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter AT and BT for process %d: ", i+1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
    }

    int completed = 0, current_time = 0;

    while(completed < n) {

        int min_time = INT_MAX;
        int min_index = -1;

        // Find process with minimum remaining time
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= current_time && p[i].remaining > 0 &&
               p[i].remaining < min_time) {
                min_time = p[i].remaining;
                min_index = i;
            }
        }

        // If no process available → CPU idle
        if(min_index == -1) {
            current_time++;
            continue;
        }

        // Execute for 1 unit time
        p[min_index].remaining--;
        current_time++;

        // If process completes
        if(p[min_index].remaining == 0) {
            completed++;

            p[min_index].completion = current_time;
            p[min_index].turnaround =
                p[min_index].completion - p[min_index].arrival;
            p[min_index].waiting =
                p[min_index].turnaround - p[min_index].burst;
        }
    }

    // Output
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);
    }

    return 0;
}