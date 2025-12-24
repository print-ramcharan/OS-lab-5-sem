#include<stdio.h>

int main(){

    int n, i, j, fNo, pages[20];
    int pf = 0, flag = 0, time = 0;
    
    printf("Enter no of pages:");
    scanf("%d", &n);

    printf("\nEnter no. of frames:");
    scanf("%d", &fNo);
    int frames[fNo];
    int uses[fNo];
    for(i = 0; i < fNo; i ++){
        frames[i] = -1;
        uses[i] = -1;
    }
    printf("\nEnter pages one by one:\n");
    for(i = 0; i < n; i ++){
        scanf("%d", &pages[i]);
    }
    
    for(i = 0; i < n; i ++){
        int page = pages[i];
        time ++;
        flag = 0;

        for(j = 0; j < fNo; j ++){
            if(frames[j] == page){
                flag = 1;
                uses[j] = time;
                break;
            }
        }
        if(!flag){
            pf ++;

            int placed = 0;
            for(j = 0; j < fNo; j ++){
                if(frames[j] == -1){
                    frames[j] = page;
                    uses[j] = time;
                    placed = 1;
                    break;
                }
            }
            if(!placed){
                int lruIndex = 0;
                for(j = 1; j <fNo; j ++){
                    if(uses[j] < uses[lruIndex]){
                        lruIndex = j;
                    }
                }
                frames[lruIndex] = page;
                uses[lruIndex] = time;
            }
        }
    }

    printf("page faults: %d", pf);
    return 0;

}