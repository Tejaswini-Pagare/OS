#include <stdio.h> 
 
struct Process { 
    int id; 
    int arrival; 
    int burst; 
    int priority; 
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
        printf("Enter priority, arrival and burst time: "); 
        scanf("%d %d %d", &p[i].priority, &p[i].arrival, &p[i].burst); 
        p[i].remaining = p[i].burst; 
    } 
 
    int time = 0, completed = 0; 
 
    while(completed < n) { 
 
        int idx = -1; 
        int hp = 9999; 
 
        // Select highest priority among arrived processes 
        for(int i = 0; i < n; i++) { 
            if(p[i].arrival <= time && p[i].remaining > 0) { 
                if(p[i].priority < hp) { 
                    hp = p[i].priority; 
                    idx = i; 
                } 
            } 
        } 
 
        // CPU idle 
        if(idx == -1) { 
            time++; 
            continue; 
        } 
 
        // Execute 1 unit 
        p[idx].remaining--; 
        time++; 
 
        // If process finishes 
        if(p[idx].remaining == 0) { 
            completed++; 
 
            p[idx].completion = time; 
            p[idx].turnaround = p[idx].completion - p[idx].arrival; 
            p[idx].waiting = p[idx].turnaround - p[idx].burst; 
        } 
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