#include <stdio.h> 
 
int main(){ 
 
    int frames, pages; 
 
    printf("Enter number of frames and pages: "); 
    scanf("%d %d",&frames,&pages); 
 
    int str[pages]; 
 
    printf("Enter Reference String: "); 
    for(int i=0;i<pages;i++){ 
        scanf("%d",&str[i]); 
    } 
 
    // Print reference string 
    printf("\nReference String:\n"); 
    for(int i=0;i<pages;i++){ 
        printf("%3d", str[i]); 
    } 
    printf("\n"); 
 
    int frame[frames]; 
    int index = 0; 
    int page_faults = 0; 
 
    // Initialize frames 
    for(int i=0;i<frames;i++){ 
        frame[i] = -1; 
    } 
 
    printf("\nPage\tFrames\t\t\tStatus\n"); 
    printf("---------------------------------------------\n"); 
 
    for(int i=0;i<pages;i++){ 
 
        int found = 0; 
 
        // Check hit 
        for(int j=0;j<frames;j++){ 
            if(str[i] == frame[j]){ 
                found = 1; 
                break; 
            } 
        } 
 
        // If not found → page fault 
        if(!found){ 
            frame[index] = str[i]; 
            index = (index + 1) % frames; 
            page_faults++; 
        } 
 
        // Print row 
        printf("%3d\t", str[i]); 
 
        for(int j=0;j<frames;j++){ 
            if(frame[j] != -1) 
                printf("%3d", frame[j]); 
            else 
                printf("  -"); 
        } 
 
        if(found) 
            printf("\tHit\n"); 
        else 
            printf("\tFault\n"); 
    } 
 
    printf("\nTotal Page Faults = %d\n", page_faults); 
 
    return 0; 
} 