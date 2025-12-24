#include <stdio.h>

#define TOTAL_BLOCKS 50
int blocks[TOTAL_BLOCKS] = {0}; // 0 = free, 1 = allocated

int main() {
    int start, length, i;

    printf("Enter the starting block: ");
    scanf("%d", &start);
    printf("Enter the length of the file: ");
    scanf("%d", &length);

    if (start < 0 || start + length > TOTAL_BLOCKS) {
        printf("Error: File exceeds disk size.\n");
        return 0;
    }

    for (i = start; i < start + length; i++) {
        if (blocks[i] == 1) {
            printf("Block %d already allocated.\n", i);
            return 0;
        }
    }

    for (i = start; i < start + length; i++) {
        blocks[i] = 1;
    }

    printf("Allocated blocks: ");
    for (i = start; i < start + length; i++)
        printf("%d ", i);

    printf("\n");
    return 0;
}
