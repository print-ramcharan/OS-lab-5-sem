// Preemptive SJF (SRTF) Scheduling
#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    int bt[20], rt[20];        // burst time, remaining time
    int wt[20], tat[20], ct[20];
    int i, t = 0, complete = 0;
    float awt = 0, atat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i]; // remaining time initially = burst time
    }

    while (complete != n) {
        int shortest = -1;
        int minm = INT_MAX;

        // find process with smallest remaining time
        for (i = 0; i < n; i++) {
            if (rt[i] > 0 && rt[i] < minm) {
                minm = rt[i];
                shortest = i;
            }
        }

        if (shortest == -1) { // CPU idle (not really possible here as AT=0)
            t++;
            continue;
        }

        rt[shortest]--;  // execute process for 1 unit
        t++;

        if (rt[shortest] == 0) {  // process finished
            complete++;
            ct[shortest] = t;     // completion time
        }
    }

    // calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i];          // since arrival time = 0
        wt[i] = tat[i] - bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nPreemptive SJF (SRTF):\n");
    printf("P\tBT\tCT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i + 1, bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time     = %.2f", awt / n);
    printf("\nAverage Turn Around Time = %.2f\n", atat / n);

    return 0;
}
