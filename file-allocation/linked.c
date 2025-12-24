#include <stdio.h>

#define TOTAL_BLOCKS 50
int blocks[TOTAL_BLOCKS] = {0};

int main() {
    int length, i, block;
    int allocated[50];

    printf("Enter number of blocks to allocate: ");
    scanf("%d", &length);

    if (length <= 0 || length > TOTAL_BLOCKS) {
        printf("Invalid length\n");
        return 0;
    }

    for (i = 0; i < length; i++) {
        printf("Enter block number %d: ", i + 1);
        scanf("%d", &block);

        if (block < 0 || block >= TOTAL_BLOCKS) {
            printf("Invalid block number\n");
            return 0;
        }
        if (blocks[block] == 1) {
            printf("Block %d already allocated\n", block);
            return 0;
        }
        allocated[i] = block;
    }

    for (i = 0; i < length; i++)
        blocks[allocated[i]] = 1;

    printf("\nLinked Allocation:\n");
    for (i = 0; i < length - 1; i++)
        printf("%d -> ", allocated[i]);
    printf("%d -> NULL\n", allocated[length - 1]);

    return 0;
}
