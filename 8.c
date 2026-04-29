#include <stdio.h> 
 
struct Process { 
    int id; 
    int arrival; 
    int burst; 
    int priority; 
    int completion; 
    int turnaround; 
    int waiting; 
    int done; 
}; 
 
int main() { 
    int n; 
    printf("Enter number of processes: "); 
    scanf("%d", &n); 
 
    struct Process p[n]; 
 
    // Input 
    for(int i = 0; i < n; i++) { 
        p[i].id = i + 1; 
        printf("Enter priority, arrival and burst time: "); 
        scanf("%d %d %d", &p[i].priority, &p[i].arrival, &p[i].burst); 
        p[i].done = 0; 
    } 
 
    int time = 0, completed = 0; 
 
    while(completed < n) { 
 
        int idx = -1; 
        int hp = 9999; // highest priority (smallest value) 
 
        // Find highest priority among arrived processes 
        for(int i = 0; i < n; i++) { 
            if(p[i].arrival <= time && p[i].done == 0) { 
                if(p[i].priority < hp) { 
                    hp = p[i].priority; 
                    idx = i; 
                } 
            } 
        } 
 
        // If no process available → CPU idle 
        if(idx == -1) { 
            time++; 
            continue; 
        } 
 
        // Execute completely 
        time += p[idx].burst; 
 
        p[idx].completion = time; 
        p[idx].turnaround = p[idx].completion - p[idx].arrival; 
        p[idx].waiting = p[idx].turnaround - p[idx].burst; 
 
        p[idx].done = 1; 
        completed++; 
    } 
 
    // Output 
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n"); 
 
    for(int i = 0; i < n; i++) { 
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].id, p[i].arrival, p[i].burst, p[i].priority, 
        p[i].completion, p[i].turnaround, p[i].waiting); 
    } 
 
    return 0; 
}