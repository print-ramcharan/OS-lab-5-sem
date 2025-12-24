// Preemptive Priority Scheduling
#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    int bt[20], rem[20], pri[20];   // burst, remaining, priority
    int wt[20], tat[20], ct[20];
    int i, t = 0, complete = 0;
    float awt = 0, atat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
        printf("Enter Priority for P%d (smaller = higher): ", i + 1);
        scanf("%d", &pri[i]);
        rem[i] = bt[i];  // remaining time
    }

    while (complete != n) {
        int idx = -1;
        int bestPri = INT_MAX;

        // pick ready process with highest priority (smallest pri value)
        for (i = 0; i < n; i++) {
            if (rem[i] > 0 && pri[i] < bestPri) {
                bestPri = pri[i];
                idx = i;
            }
        }

        if (idx == -1) { // CPU idle (not really here as AT=0)
            t++;
            continue;
        }

        rem[idx]--;  // run chosen process for 1 time unit
        t++;

        if (rem[idx] == 0) {  // finished
            complete++;
            ct[idx] = t;      // completion time
        }
    }

    // calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i];        // AT = 0
        wt[i] = tat[i] - bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nPreemptive Priority Scheduling:\n");
    printf("P\tPR\tBT\tCT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, pri[i], bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time     = %.2f", awt / n);
    printf("\nAverage Turn Around Time = %.2f\n", atat / n);

    return 0;
}
