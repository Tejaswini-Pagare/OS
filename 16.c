#include <stdio.h> 
#include <stdlib.h> 
int main() { 
int n, head; 
printf("Enter number of requests: "); 
scanf("%d", &n); 
int req[n]; 
printf("Enter request queue: "); 
for(int i = 0; i < n; i++) { 
scanf("%d", &req[i]); 
} 
printf("Enter initial head position: "); 
scanf("%d", &head); 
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
// move right side 
for(int i = index; i < n; i++){ 
total_seek += abs(req[i] - head); 
head = req[i]; 
printf(" -> %d", head); 
} 
// jump to first request (not 0) 
if(index > 0){ 
total_seek += abs(head - req[0]); 
head = req[0]; 
printf(" -> %d", head); 
} 
// service remaining 
for(int i = 1; i < index; i++){ 
total_seek += abs(req[i] - head); 
head = req[i]; 
printf(" -> %d", head); 
} 
printf("\nTotal Seek Time = %d\n", total_seek); 
return 0; 
}