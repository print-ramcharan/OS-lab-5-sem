#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>

int main(){
    pid_t pid;

    pid = fork();

    if(pid < 0){
        perror("failed to fork");
        return 1;
    }
    printf("Original process id: %d\n", getpid());
    if(pid == 0){
        printf("child process.\n");
        printf("parent process id: %d\n", getppid());
        printf("child process id: %d\n", getpid());
        printf("user id: %d\n", getuid());
    }else{
     
        wait(NULL);
        printf("Child finished. Back to parent PID: %d\n", getpid());
        printf("parent process.\n");
        printf("parent process id: %d\n", getppid());
        printf("child process id: %d\n", getpid());
        printf("user id: %d\n", getuid()); 
    }
}