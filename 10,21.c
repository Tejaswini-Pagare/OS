 
#include <stdio.h> 
 
int main(){ 
 
    int frames, pages; 
 
    printf("Enter number of frames and pages: "); 
    scanf("%d %d",&frames,&pages); 
 
    int str[pages]; 
 
    printf("Enter String: "); 
    for(int i=0;i<pages;i++){ 
        scanf("%d",&str[i]); 
    } 
 
    printf("\nString:\t"); 
    for(int i=0;i<pages;i++){ 
        printf("%d ",str[i]); 
    } 
 
    int frame[frames]; 
    int time[frames]; 
    int page_faults = 0; 
 
    // Initialize 
    for(int i=0;i<frames;i++){ 
        frame[i] = -1; 
        time[i] = -1; 
    } 
 
    printf("\n\nPage\tFrames\t\tStatus\n"); 
 
    for(int i=0;i<pages;i++){ 
 
        int found = 0; 
 
        // Check HIT 
        for(int j=0;j<frames;j++){ 
            if(frame[j] == str[i]){ 
                found = 1; 
                time[j] = i; 
                break; 
            } 
        } 
 
        if(!found){ 
 
            int empty_index = -1; 
 
            // Find empty frame 
            for(int j=0;j<frames;j++){ 
                if(frame[j] == -1){ 
                    empty_index = j; 
                    break; 
                } 
            } 
 
            if(empty_index != -1){ 
                frame[empty_index] = str[i]; 
                time[empty_index] = i; 
            } 
            else{ 
                int lru_index = 0; 
 
                for(int j=1;j<frames;j++){ 
                    if(time[j] < time[lru_index]){ 
                        lru_index = j; 
                    } 
                } 
 
                frame[lru_index] = str[i]; 
                time[lru_index] = i; 
            } 
 
            page_faults++; 
        } 
 
        // Print row 
        printf("%d\t",str[i]); 
 
        for(int j=0;j<frames;j++){ 
            if(frame[j] != -1) 
                printf("%d\t",frame[j]); 
            else 
                printf("-\t"); 
        } 
 
        if(found) 
            printf("Hit\n"); 
        else 
            printf("Fault\n"); 
    } 
 
    printf("\nTotal Page Faults = %d\n",page_faults); 
 
    return 0; 
} 