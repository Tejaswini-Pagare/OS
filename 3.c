#include <stdio.h> 
 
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
 
    int n, tq; 
    printf("Enter number of processes and time quantum: "); 
    scanf("%d %d", &n, &tq); 
 
    struct Process p[n]; 
 
    // Input 
    for(int i = 0; i < n; i++) { 
        p[i].id = i + 1; 
        printf("Enter arrival and burst time of process %d: ", i+1); 
        scanf("%d %d", &p[i].arrival, &p[i].burst); 
        p[i].remaining = p[i].burst; 
    } 
 
    int queue[1000]; 
    int front = 0, rear = 0; 
    int visited[n]; 
 
    // Initialize visited 
    for(int i = 0; i < n; i++) 
        visited[i] = 0; 
 
    int time = 0, completed = 0; 
 
    while(completed < n) { 
 
        // Add processes that have arrived 
        for(int i = 0; i < n; i++) { 
            if(p[i].arrival <= time && visited[i] == 0) { 
                queue[rear++] = i; 
                visited[i] = 1; 
            } 
        } 
 
        // If queue empty → CPU idle 
        if(front == rear) { 
            time++; 
            continue; 
        } 
 
        // Get next process from queue 
        int idx = queue[front++]; 
 
        // Execute for time quantum or remaining time 
        int exec = (p[idx].remaining < tq) ? p[idx].remaining : tq; 
 
        p[idx].remaining -= exec; 
        time += exec; 
 
        // Add newly arrived processes 
        for(int i = 0; i < n; i++) { 
            if(p[i].arrival <= time && visited[i] == 0) { 
                queue[rear++] = i; 
                visited[i] = 1; 
            } 
        } 
 
        // If process not finished → push back into queue 
        if(p[idx].remaining > 0) { 
            queue[rear++] = idx; 
        } 
        else { 
            completed++; 
            p[idx].completion = time; 
            p[idx].turnaround = p[idx].completion - p[idx].arrival; 
            p[idx].waiting = p[idx].turnaround - p[idx].burst; 
        } 
    } 
 
    // Output 
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n"); 
 
    for(int i = 0; i < n; i++) { 
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].id, p[i].arrival, p[i].burst, 
        p[i].completion, p[i].turnaround, p[i].waiting); 
    } 
 
    return 0; 
}