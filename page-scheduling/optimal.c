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

int main() {
    int n, f;
    int pages[MAX_PAGES];
    int frames[MAX_FRAMES];
    int i, j, k, faults = 0, hit;

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);

    printf("Enter the reference string (space separated):\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize frames to empty
    for (i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nOptimal Page Replacement:\n");

    for (i = 0; i < n; i++) {
        hit = 0;

        // Check if page is already in a frame
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                hit = 1;
                break;
            }
        }

        if (!hit) {
            // Find empty frame first
            int placed = 0;
            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    frames[j] = pages[i];
                    placed = 1;
                    faults++;
                    break;
                }
            }

            // If no empty frame, apply Optimal replacement
            if (!placed) {
                int farthestIndex = -1;
                int posToReplace = -1;

                for (j = 0; j < f; j++) {
                    int nextUse = -1;
                    for (k = i + 1; k < n; k++) {
                        if (pages[k] == frames[j]) {
                            nextUse = k;
                            break;
                        }
                    }

                    // If page is never used again, replace it immediately
                    if (nextUse == -1) {
                        posToReplace = j;
                        break;
                    }

                    // Keep the page with farthest next use
                    if (nextUse > farthestIndex) {
                        farthestIndex = nextUse;
                        posToReplace = j;
                    }
                }

                frames[posToReplace] = pages[i];
                faults++;
            }
        }

        printf("Page %d ->", pages[i]);
        printFrames(frames, f);
    }

    printf("\nTotal Page Faults (Optimal) = %d\n", faults);

    return 0;
}
