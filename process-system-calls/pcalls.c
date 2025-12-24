#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {  
        // Child Process
        printf("Child PID: %d\n", getpid());
        execl("/bin/ls", "ls", NULL);  // Replaces child with ls command
        exit(0);  // If exec fails
    } else {
        // Parent Process
        wait(NULL);  // Wait for child to finish
        printf("Parent PID: %d\n", getpid());
    }
    return 0;
}
