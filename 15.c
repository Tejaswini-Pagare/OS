#include <stdio.h> 
#include <stdlib.h> 
int main() { 
int n, head, direction; 
printf("Enter number of requests: "); 
scanf("%d", &n); 
int req[n]; 
printf("Enter request queue: "); 
for(int i = 0; i < n; i++) { 
scanf("%d", &req[i]); 
} 
printf("Enter initial head position: "); 
scanf("%d", &head); 
printf("Enter direction (1 = right, 0 = left): "); 
scanf("%d", &direction); 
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
 
    for(index = 0; index < n; index++){ 
        if(req[index] >= head) 
            break; 
    } 
 
    if(direction == 1){ // right 
 
        for(int i = index; i < n; i++){ 
            total_seek += abs(req[i] - head); 
            head = req[i]; 
            printf(" -> %d", head); 
        } 
 
        for(int i = index-1; i >= 0; i--){ 
            total_seek += abs(req[i] - head); 
            head = req[i]; 
            printf(" -> %d", head); 
        } 
    } 
    else{ // left 
 
        for(int i = index-1; i >= 0; i--){ 
            total_seek += abs(req[i] - head); 
            head = req[i]; 
            printf(" -> %d", head); 
        } 
 
        for(int i = index; i < n; i++){ 
            total_seek += abs(req[i] - head); 
            head = req[i]; 
            printf(" -> %d", head); 
        } 
    } 
 
printf("\nTotal Seek Time = %d\n", total_seek); 
return 0; 
}