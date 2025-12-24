#include <stdio.h>

#define MAX 20

void fcfs(int n, int bt[]) {
    int wt[MAX], tat[MAX];
    float awt = 0, atat = 0;

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + bt[i - 1];

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nFCFS Scheduling:\n");
    printf("P\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);

    printf("Avg WT = %.2f, Avg TAT = %.2f\n", awt / n, atat / n);
}

void sjf(int n, int bt[]) {
    int wt[MAX], tat[MAX], p[MAX], temp;
    float awt = 0, atat = 0;

    for (int i = 0; i < n; i++)
        p[i] = i + 1;

    // sort by burst time (ascending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bt[j] < bt[i]) {
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = p[i];  p[i] = p[j];  p[j] = temp;
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + bt[i - 1];

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nSJF (Non-preemptive) Scheduling:\n");
    printf("P\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\n", p[i], bt[i], wt[i], tat[i]);

    printf("Avg WT = %.2f, Avg TAT = %.2f\n", awt / n, atat / n);
}

void priority_scheduling(int n, int bt[], int pri[]) {
    int wt[MAX], tat[MAX], p[MAX];
    int temp;
    float awt = 0, atat = 0;

    for (int i = 0; i < n; i++)
        p[i] = i + 1;

    // sort by priority (ascending = higher priority)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (pri[j] < pri[i]) {
                temp = pri[i]; pri[i] = pri[j]; pri[j] = temp;
                temp = bt[i];  bt[i] = bt[j];   bt[j] = temp;
                temp = p[i];   p[i] = p[j];    p[j] = temp;
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + bt[i - 1];

    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nPriority (Non-preemptive) Scheduling:\n");
    printf("P\tPR\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i], pri[i], bt[i], wt[i], tat[i]);

    printf("Avg WT = %.2f, Avg TAT = %.2f\n", awt / n, atat / n);
}

void round_robin(int n, int bt[], int quantum) {
    int rem_bt[MAX], wt[MAX], tat[MAX];
    float awt = 0, atat = 0;
    int t = 0;

    for (int i = 0; i < n; i++)
        rem_bt[i] = bt[i];

    while (1) {
        int done = 1;

        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                done = 0;

                if (rem_bt[i] > quantum) {
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    t += rem_bt[i];
                    wt[i] = t - bt[i];
                    rem_bt[i] = 0;
                }
            }
        }
        if (done)
            break;
    }

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        awt += wt[i];
        atat += tat[i];
    }

    printf("\nRound Robin Scheduling (Q = %d):\n", quantum);
    printf("P\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);

    printf("Avg WT = %.2f, Avg TAT = %.2f\n", awt / n, atat / n);
}

int main() {
    int n, bt[MAX], pri[MAX], choice, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter burst time for each process:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    while (1) {
        printf("\nCPU Scheduling Algorithms\n");
        printf("1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        // Make local copies of bt for algorithms that modify it (sjf, priority)
        int temp_bt[MAX], temp_pri[MAX];
        for (int i = 0; i < n; i++) temp_bt[i] = bt[i];

        switch (choice) {
        case 1:
            fcfs(n, temp_bt);
            break;

        case 2:
            sjf(n, temp_bt);
            break;

        case 3:
            printf("Enter priority for each process (smaller = higher priority):\n");
            for (int i = 0; i < n; i++) {
                printf("P%d: ", i + 1);
                scanf("%d", &pri[i]);
                temp_pri[i] = pri[i];
            }
            priority_scheduling(n, temp_bt, temp_pri);
            break;

        case 4:
            printf("Enter time quantum: ");
            scanf("%d", &quantum);
            round_robin(n, temp_bt, quantum);
            break;

        case 5:
            return 0;

        default:
            printf("Invalid choice\n");
        }
    }
}
