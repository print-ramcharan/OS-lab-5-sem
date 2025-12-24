#include<stdio.h>

int main(){

    int n, i, j, fNo, pages[20];
    int pf = 0, flag = 0, next = 0;
    
    printf("Enter no of pages:");
    scanf("%d", &n);

    printf("\nEnter no. of frames:");
    scanf("%d", &fNo);
    int frames[fNo];

    for(i = 0; i < fNo; i ++){
        frames[i] = -1;
    }
    printf("\nEnter pages one by one:\n");
    for(i = 0; i < n; i ++){
        scanf("%d", &pages[i]);
    }
    
    for(i = 0; i < n; ){
        flag = 0;
        for(j = 0; j < fNo; j ++){
            if(frames[j] == pages[i]){
                
                flag = 1;
                break;
            }
        }
        if(!flag){
            pf ++;
            frames[next] = pages[i];
            next = (next + 1) % fNo;
            
        }
        i ++;
        
    }

    printf("page faults: %d", pf);
    return 0;

}