#include<stdio.h>

int main(){

    int n, bt[20], wt[20], tat[20], p[20];
    int i, j, temp;

    printf("Enter no. of process:");
    scanf("%d", &n);

    printf("Enter burst time for each process:\n");
    for(i = 0; i < n; i ++){
        scanf("%d", &bt[i]);
        p[i] = i + 1;
    }

    for(i = 0; i < n - 1; i ++){
        for(j = 0; j < n - i - 1; j ++){
            if(bt[j] > bt[j + 1]){
                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    wt[0] = 0;

    for(i = 1; i < n; i ++){
        wt[i] = bt[i - 1] + wt[i - 1];
    }

    for(i = 0; i < n; i ++){
        tat[i] = bt[i] + wt[i];
    }

    printf("Process\tBT\tWT\tTAT\n");
    for(i = 0; i < n; i ++){
        printf("%d\t%d\t%d\t%d\n", p[i], bt[i], wt[i], tat[i]);
    }

    return 0;
}