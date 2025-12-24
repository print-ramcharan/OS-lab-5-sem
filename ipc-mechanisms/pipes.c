#include<stdio.h>
#include<unistd.h>
#include<string.h>


int main(){
    int fd[2];
    pid_t pid;
    char write_buff[] = "Hello from parent";
    char read_buff[20];

    if(pipe(fd) == -1){
        perror("failed to create pipe");
        return 1;
    }

    pid = fork();
    if(pid == 0){
        close(fd[1]);
        read(fd[0], read_buff, sizeof(read_buff));
        printf("\nchild received: %s", read_buff);
        close(fd[0]);
    }
    if(pid > 0){
        printf("Parent side\n");
        close(fd[0]);
        write(fd[1], write_buff, strlen(write_buff) + 1);
        printf("parent sent message\n");
        close(fd[1]);
    }
    return 0;
}