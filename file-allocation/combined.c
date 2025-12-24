#include <stdio.h>

#define TOTAL_BLOCKS 50

int blocks[TOTAL_BLOCKS];   // 0 = free, 1 = allocated

void contiguous_allocation() {
    int start, length, i;

    printf("\nEnter the starting block: ");
    scanf("%d", &start);
    printf("Enter the length of the file: ");
    scanf("%d", &length);

    if (start < 0 || start + length > TOTAL_BLOCKS) {
        printf("Error: File exceeds disk size.\n");
        return;
    }

    for (i = start; i < start + length; i++) {
        if (blocks[i] == 1) {
            printf("Block %d is already allocated. Try again.\n", i);
            return;
        }
    }

    for (i = start; i < start + length; i++) {
        blocks[i] = 1;
    }

    printf("File allocated from Block %d to %d\n", start, start + length - 1);
}

void linked_allocation() {
    int length, i, block;
    int blocks_needed[TOTAL_BLOCKS];

    printf("\nEnter the number of blocks in the file: ");
    scanf("%d", &length);

    if (length <= 0 || length > TOTAL_BLOCKS) {
        printf("Invalid length.\n");
        return;
    }

    for (i = 0; i < length; i++) {
        printf("Enter block number %d: ", i + 1);
        scanf("%d", &block);

        if (block < 0 || block >= TOTAL_BLOCKS) {
            printf("Invalid block number.\n");
            return;
        }

        if (blocks[block] == 0) {
            blocks_needed[i] = block;
        } else {
            printf("Block %d is already allocated.\n", block);
            return;
        }
    }

    for (i = 0; i < length; i++) {
        blocks[blocks_needed[i]] = 1;
    }

    printf("\nFile allocated using Linked Allocation.\n");
    printf("Block links:\n");
    for (i = 0; i < length - 1; i++) {
        printf("%d --> %d\n", blocks_needed[i], blocks_needed[i + 1]);
    }
    printf("%d --> NULL\n", blocks_needed[length - 1]);
}

void indexed_allocation() {
    int index_block, n, i, b;
    int data_blocks[TOTAL_BLOCKS];

    printf("\nEnter the index block number: ");
    scanf("%d", &index_block);

    if (index_block < 0 || index_block >= TOTAL_BLOCKS) {
        printf("Invalid index block.\n");
        return;
    }

    if (blocks[index_block] == 1) {
        printf("Index block already allocated.\n");
        return;
    }

    printf("Enter the number of data blocks to be allocated: ");
    scanf("%d", &n);

    if (n <= 0 || n > TOTAL_BLOCKS) {
        printf("Invalid number of blocks.\n");
        return;
    }

    printf("Enter %d block numbers:\n", n);
    for (i = 0; i < n; i++) {
        printf("Block %d: ", i + 1);
        scanf("%d", &b);

        if (b < 0 || b >= TOTAL_BLOCKS) {
            printf("Invalid block number.\n");
            return;
        }

        if (blocks[b] == 0) {
            data_blocks[i] = b;
        } else {
            printf("Block %d is already allocated.\n", b);
            return;
        }
    }

    blocks[index_block] = 1;
    for (i = 0; i < n; i++) {
        blocks[data_blocks[i]] = 1;
    }

    printf("\nFile allocated using Indexed Allocation.\n");
    printf("Index Block: %d\n", index_block);
    printf("Points to blocks: ");
    for (i = 0; i < n; i++) {
        printf("%d ", data_blocks[i]);
    }
    printf("\n");
}

void display_status() {
    int i;
    printf("\nDisk Block Status (0 = Free, 1 = Allocated):\n");
    for (i = 0; i < TOTAL_BLOCKS; i++) {
        printf("%d ", blocks[i]);
    }
    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n====== FILE ALLOCATION METHODS ======\n");
        printf("1. Contiguous Allocation\n");
        printf("2. Linked Allocation\n");
        printf("3. Indexed Allocation\n");
        printf("4. Display Disk Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: contiguous_allocation(); break;
            case 2: linked_allocation(); break;
            case 3: indexed_allocation(); break;
            case 4: display_status(); break;
            case 5: printf("Exiting program...\n"); return 0;
            default: printf("Invalid choice. Try again.\n");
        }
    }
}
