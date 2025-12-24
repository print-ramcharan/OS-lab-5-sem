#include <stdio.h>

#define MAX_PAGES 50
#define MAX_FRAMES 10

void printFrames(int frames[], int f) {
    for (int i = 0; i < f; i++) {
        if (frames[i] == -1)
            printf(" - ");
        else
            printf(" %d ", frames[i]);
    }
    printf("\n");
}

void fifo(int pages[], int n, int f) {
    int frames[MAX_FRAMES];
    int i, j, k, pos = 0, faults = 0, hit;

    for (i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nFIFO Page Replacement:\n");
    for (i = 0; i < n; i++) {
        hit = 0;
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                hit = 1;
                break;
            }
        }

        if (!hit) {
            frames[pos] = pages[i];
            pos = (pos + 1) % f;
            faults++;
        }

        printf("Page %d ->", pages[i]);
        printFrames(frames, f);
    }

    printf("\nTotal Page Faults (FIFO) = %d\n", faults);
}

void lru(int pages[], int n, int f) {
    int frames[MAX_FRAMES], last_used[MAX_FRAMES];
    int i, j, k, time = 0, faults = 0, hit, min_time, pos;

    for (i = 0; i < f; i++) {
        frames[i] = -1;
        last_used[i] = -1;
    }

    printf("\nLRU Page Replacement:\n");
    for (i = 0; i < n; i++) {
        time++;
        hit = 0;

        // Check if page is already in a frame
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                hit = 1;
                last_used[j] = time;   // recently used
                break;
            }
        }

        if (!hit) {
            // find empty frame first
            pos = -1;
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }

            // if no empty frame, replace LRU
            if (pos == -1) {
                min_time = last_used[0];
                pos = 0;
                for (j = 1; j < f; j++) {
                    if (last_used[j] < min_time) {
                        min_time = last_used[j];
                        pos = j;
                    }
                }
            }

            frames[pos] = pages[i];
            last_used[pos] = time;
            faults++;
        }

        printf("Page %d ->", pages[i]);
        printFrames(frames, f);
    }

    printf("\nTotal Page Faults (LRU) = %d\n", faults);
}

int main() {
    int n, f, pages[MAX_PAGES];
    int i, choice;

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);

    printf("Enter the reference string (space separated):\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    while (1) {
        printf("\nPage Replacement Algorithms\n");
        printf("1. FIFO\n2. LRU\n3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            fifo(pages, n, f);
            break;
        case 2:
            lru(pages, n, f);
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
