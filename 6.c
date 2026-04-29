#include <stdio.h> 
 
struct Process { 
    int id, arrival, burst; 
    int completion, turnaround, waiting; 
}; 
 
int main() { 
    int n; 
    printf("Enter number of processes: "); 
    scanf("%d", &n); 
 
    struct Process p[n]; 
 
    for(int i = 0; i < n; i++) { 
        p[i].id = i + 1; 
        printf("Enter arrival and burst time of process %d: ", i+1); 
        scanf("%d %d", &p[i].arrival, &p[i].burst); 
    } 
 
    // Sort by arrival time (simple bubble sort) 
    for(int i = 0; i < n-1; i++) { 
        for(int j = 0; j < n-i-1; j++) { 
            if(p[j].arrival > p[j+1].arrival) { 
                struct Process temp = p[j]; 
                p[j] = p[j+1]; 
                p[j+1] = temp; 
            } 
        } 
    } 
 
    int time = 0; 
 
    for(int i = 0; i < n; i++) { 
 
        if(time < p[i].arrival) 
            time = p[i].arrival; 
 
        time += p[i].burst; 
 
        p[i].completion = time; 
        p[i].turnaround = p[i].completion - p[i].arrival; 
        p[i].waiting = p[i].turnaround - p[i].burst; 
    } 
 
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n"); 
 
    for(int i = 0; i < n; i++) { 
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].id, p[i].arrival, p[i].burst, 
        p[i].completion, p[i].turnaround, p[i].waiting); 
    } 
 
    return 0; 
}