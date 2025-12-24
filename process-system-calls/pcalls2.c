#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>

int main() {
    printf("UID: %d\n", getuid());
    nice(5);       // reduce priority
    sleep(2);      // pause for 2 seconds
    return 0;
}
