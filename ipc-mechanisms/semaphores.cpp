#include<iostream>
#include<thread>
#include<semaphore.h>
#include<unistd.h>

using namespace std;
sem_t sem1;

void worker(int id){

    cout << "Thread " << id << " waiting for semaphore..." << endl;
    sem_wait(&sem1);
    cout << "Thread " << id << " entered critical section." << endl;
    sleep(1);
    cout << "Thread " << id << " leaving critical section." << endl;
    sem_post(&sem1);
}

int main(){
    sem_init(&sem1, 0, 1);

    thread t1(worker, 1);
    thread t2(worker, 2);

    t1.join();
    t2.join();

    sem_destroy(&sem1);

    cout << "Both threads finished.\n";
    return 0;
}