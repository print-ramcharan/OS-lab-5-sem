#include <stdio.h>

#define MAX_P 10   // max processes
#define MAX_R 3    // A, B, C

struct Process {
    int alloc[MAX_R];  // allocated
    int max[MAX_R];    // maximum
    int need[MAX_R];   // need = max - alloc
    int finished;
};

int main() {
    int n, i, j;
    struct Process p[MAX_P];
    int avail[MAX_R];
    int safeSeq[MAX_P], count = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input allocation and max
    for (i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i);
        printf("Enter Allocation (A B C): ");
        for (j = 0; j < MAX_R; j++)
            scanf("%d", &p[i].alloc[j]);

        printf("Enter Max (A B C): ");
        for (j = 0; j < MAX_R; j++)
            scanf("%d", &p[i].max[j]);

        // need = max - alloc
        for (j = 0; j < MAX_R; j++)
            p[i].need[j] = p[i].max[j] - p[i].alloc[j];

        p[i].finished = 0;
    }

    // Available
    printf("\nEnter Available resources (A B C): ");
    for (j = 0; j < MAX_R; j++)
        scanf("%d", &avail[j]);

    // Banker's safety algorithm
    while (count < n) {
        int found = 0;

        for (i = 0; i < n; i++) {
            if (!p[i].finished) {
                int canRun = 1;
                for (j = 0; j < MAX_R; j++) {
                    if (p[i].need[j] > avail[j]) {
                        canRun = 0;
                        break;
                    }
                }

                if (canRun) {
                    // this process can finish
                    for (j = 0; j < MAX_R; j++)
                        avail[j] += p[i].alloc[j];

                    p[i].finished = 1;
                    safeSeq[count++] = i;
                    found = 1;
                }
            }
        }

        if (!found)  // no process could be finished in this pass
            break;
    }

    if (count == n) {
        int k;
        printf("\nSystem is in SAFE state.\nSafe sequence: ");
        for (k = 0; k < n; k++)
            printf("P%d ", safeSeq[k]);
        printf("\n");
    } else {
        printf("\nSystem is NOT in safe state (deadlock possible).\n");
        printf("Processes that cannot finish: ");
        for (i = 0; i < n; i++) {
            if (!p[i].finished)
                printf("P%d ", i);
        }
        printf("\n");
    }

    return 0;
}
