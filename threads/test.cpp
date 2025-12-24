#include<iostream>
#include<thread>
#include<mutex>

using namespace std;

int counter = 0;
mutex m;
void task(int id){
    for(int i = 0; i < 10000; i ++){
        m.lock();
        counter ++;
        m.unlock();
    }
}
int main(){
    thread t1(task, 1);
    thread t2(task, 2);

    t1.join();
    t2.join();
    cout << "Counter = " << counter << endl;
    cout<<"All threads done.";
    return 0;
}
