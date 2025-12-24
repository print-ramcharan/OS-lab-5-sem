#include <stdio.h>
#define MAX 20

int main() {
    int n, bt[MAX], pri[MAX], p[MAX];
    int wt[MAX], tat[MAX];
    float awt = 0, atat = 0;
    int i, j, temp;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        p[i] = i + 1;
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
        printf("Enter Priority for P%d: ", i + 1);
        scanf("%d", &pri[i]); // smaller number = higher priority
    }

    // Sort by priority (ascending)
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (pri[j] < pri[i]) {
                temp = pri[i]; pri[i] = pri[j]; pri[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = p[i];  p[i] = p[j];  p[j] = temp;
            }
        }
    }

    wt[0] = 0; // first process has zero waiting time
    for (i = 1; i < n; i++)
        wt[i] = wt[i - 1] + bt[i - 1];

    for (i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nPriority Scheduling (Non-Preemptive):\n");
    printf("P\tPR\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i], pri[i], bt[i], wt[i], tat[i]);

    printf("\nAverage Waiting Time     = %.2f", awt / n);
    printf("\nAverage Turn Around Time = %.2f\n", atat / n);

    return 0;
}
