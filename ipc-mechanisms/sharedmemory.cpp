#include<iostream>
#include<unistd.h>
#include<semaphore.h>
#include<sys/ipc.h>
#include<sys/types.h>
#include<cstring>
#include<sys/shm.h>

using namespace std;

int main(){
    int shmid;
    char *shmaddr;
    key_t key = 1234;

    shmid = shmget(key, 1024, IPC_CREAT | 0666);
    if(shmid < 0){
        perror("shmget failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }else if(pid == 0){
        shmaddr = (char *)shmat(shmid, nullptr, 0);
        if(shmaddr == (char *) - 1){
            perror("unalbe to attach");
            return 1;
        }
        cout << "Child reads from shared memory: " << shmaddr << endl;
        shmdt(shmaddr);
    }else{
        shmaddr = (char*) shmat(shmid, nullptr, 0);
        if(shmaddr == (char *) - 1){
            perror("unalbe to attach");
            return 1;
        }
        const char msg[] = "Hello from parent";
        strcpy(shmaddr, msg);
        cout << "Parent wrote to shared memory.\n";

        shmdt(shmaddr);
        sleep(1);

        shmctl(shmid, IPC_RMID, nullptr);

    }
    return 0;

}