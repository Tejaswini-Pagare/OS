#include <stdio.h> 
#include <stdlib.h> 
int main() { 
int n, head, size; 
printf("Enter number of requests: "); 
scanf("%d", &n); 
int req[n]; 
printf("Enter request queue: "); 
for(int i = 0; i < n; i++) { 
scanf("%d", &req[i]); 
} 
printf("Enter initial head position: "); 
scanf("%d", &head); 
printf("Enter disk size (max cylinder): "); 
    scanf("%d", &size); 
 
    // sort requests 
    for(int i = 0; i < n-1; i++){ 
        for(int j = 0; j < n-i-1; j++){ 
            if(req[j] > req[j+1]){ 
                int temp = req[j]; 
                req[j] = req[j+1]; 
                req[j+1] = temp; 
            } 
        } 
    } 
 
    int total_seek = 0; 
 
    printf("\nSeek Sequence: %d", head); 
 
    int index; 
 
    // find first request >= head 
    for(index = 0; index < n; index++){ 
        if(req[index] >= head) 
            break; 
    } 
 
    // move right side 
    for(int i = index; i < n; i++){ 
        total_seek += abs(req[i] - head); 
        head = req[i]; 
        printf(" -> %d", head); 
    } 
 
    // go to end 
    total_seek += abs((size - 1) - head); 
    head = size - 1; 
    printf(" -> %d", head); 
 
    // jump to beginning 
    total_seek += abs((size - 1) - 0); 
    head = 0; 
    printf(" -> %d", head); 
 
    // service left side 
    for(int i = 0; i < index; i++){ 
total_seek += abs(req[i] - head); 
head = req[i]; 
printf(" -> %d", head); 
} 
printf("\nTotal Seek Time = %d\n", total_seek); 
return 0; 
}