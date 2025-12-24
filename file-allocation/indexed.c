#include <stdio.h>

#define TOTAL_BLOCKS 50
int blocks[TOTAL_BLOCKS] = {0};

int main() {
    int indexBlock, count, i, b;
    int dataBlocks[50];

    printf("Enter index block: ");
    scanf("%d", &indexBlock);

    if (indexBlock < 0 || indexBlock >= TOTAL_BLOCKS) {
        printf("Invalid index block\n");
        return 0;
    }
    if (blocks[indexBlock] == 1) {
        printf("Index block already allocated\n");
        return 0;
    }

    printf("Enter number of data blocks: ");
    scanf("%d", &count);

    for (i = 0; i < count; i++) {
        printf("Block %d: ", i + 1);
        scanf("%d", &b);

        if (b < 0 || b >= TOTAL_BLOCKS) {
            printf("Invalid block number\n");
            return 0;
        }
        if (blocks[b] == 1) {
            printf("Block %d already allocated\n", b);
            return 0;
        }

        dataBlocks[i] = b;
    }

    blocks[indexBlock] = 1;
    for (i = 0; i < count; i++)
        blocks[dataBlocks[i]] = 1;

    printf("\nIndexed Allocation Successful\n");
    printf("Index Block: %d → ", indexBlock);
    for (i = 0; i < count; i++)
        printf("%d ", dataBlocks[i]);
    printf("\n");

    return 0;
}
