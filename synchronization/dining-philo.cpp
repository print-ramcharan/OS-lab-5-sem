#include<iostream>
#include<semaphore.h>
#include<mutex>
#include<unistd.h>
#include<thread>


using namespace std;

const int N = 5;

sem_t forks[N];
sem_t room;

void philosopher(int id){
    while(true){
        cout << "Philosopher " << id << " is thinking.\n";
        sleep(1);

        sem_wait(&room);

        int left, right;
        if(id == N - 1){
            left = (id + 1) % N;
            right = id;
        }
        else{
            left = id;
            right = (id + 1) % N;
        }
        

        sem_wait(&forks[left]);
        sem_wait(&forks[right]);

        cout << "Philosopher " << id << " is eating.\n";
        sleep(1);

        sem_post(&forks[right]);
        sem_post(&forks[left]);

        sem_post(&room); 
        // for lab, break after one eat
        cout << "Philosopher " << id << " finished eating once.\n";
        break;
    }
}

int main(){

    for(int i = 0; i < N; i ++){
        sem_init(&forks[i], 0, 1);

    }

    sem_init(&room, 0, N - 1);

    thread ph[N];

    for(int i = 0; i < N; i ++){
        ph[i] = thread(philosopher, i);
    }

    for(int i = 0; i < N; i ++){
        ph[i]. join();

    }


    for (int i = 0; i < N; i++) {
        sem_destroy(&forks[i]);
    }
    sem_destroy(&room);

    cout << "All philosophers finished once.\n";
    return 0;
}
