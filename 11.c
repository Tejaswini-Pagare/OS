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
 
    int frame[frames]; 
    int page_faults = 0; 
 
    for(int i=0;i<frames;i++){ 
        frame[i] = -1; 
    } 
 
    printf("\nPage\tFrames\t\tStatus\n"); 
    printf("---------------------------------\n"); 
 
    for(int i=0;i<pages;i++){ 
 
        int found = 0; 
 
        for(int j=0;j<frames;j++){ 
            if(frame[j] == str[i]){ 
                found = 1; 
                break; 
            } 
        } 
 
        if(!found){ 
 
            int empty = -1; 
 
            for(int j=0;j<frames;j++){ 
                if(frame[j] == -1){ 
                    empty = j; 
                    break; 
                } 
            } 
 
            if(empty != -1){ 
                frame[empty] = str[i]; 
            } 
            else{ 
                int far = -1; 
                int idx = 0; 
 
                for(int j=0;j<frames;j++){ 
 
                    int k; 
 
                    for(k = i+1; k < pages; k++){ 
                        if(frame[j] == str[k]) 
                            break; 
                    } 
 
                    // not used again 
                    if(k == pages){ 
                        idx = j; 
                        break; 
                    } 
 
                    // farthest future use 
                    if(k > far){ 
                        far = k; 
                        idx = j; 
                    } 
                } 
 
                frame[idx] = str[i]; 
            } 
 
            page_faults++; 
        } 
 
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