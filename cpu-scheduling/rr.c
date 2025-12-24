#include<stdio.h>

int main(){

    int n, bt[20], rem_bt[20], wt[20], tat[20];
    int time = 0, done, qt, i;

    printf("Enter no. of process:");
    scanf("%d", &n);

    printf("Enter burst time for each process:\n");
    for(i = 0; i < n; i ++){
        scanf("%d", &bt[i]);
        rem_bt[i] = bt[i];
        wt[i] = 0;
        tat[i] = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &qt);

    do{
        done = 1;

        for(i = 0; i < n; i ++){
            if(rem_bt[i] > 0){
                done = 0;
                if(rem_bt[i] > qt){
                    time += qt;
                    rem_bt[i] -= qt;
                }else{
                    
                    time += rem_bt[i];
                    wt[i] = time - bt[i];
                    rem_bt[i] = 0;
                }
            }
        }
    }while(!done);

    for(i = 0; i < n; i ++){
        tat[i] = bt[i] + wt[i];
    }

    printf("\nProcess\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    return 0;

}