#include<iostream>
#include<thread>
#include<unistd.h>
#include<semaphore.h>
#include<mutex>

using namespace std;

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;


sem_t empty;
sem_t full;

mutex m;

void producer(){

    int item;
    for(int i = 1; i <=10; i ++){
        item = i;

        sem_wait(&empty);
        m.lock();
        buffer[in] = item;
        cout << "Producer produced item " << item << endl;
        in = (in + 1) % SIZE;
        m.unlock();
        sem_post(&full);

        sleep(1);
    }
}

void consumer(){
    int item;
    for(int i = 1; i <= 10; i ++){

        sem_wait(&full);
        m.lock();
        item = buffer[out];
        cout << "Consumer consumed item " << item << endl;
        out = (out + 1) % SIZE;
        m.unlock();
        sem_post(&empty);

        sleep(1);
    }
}

int main(){
    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    sem_destroy(&empty);
    sem_destroy(&full);
    return 0;
}