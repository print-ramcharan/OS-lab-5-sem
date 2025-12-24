// multiple_threads.cpp
#include <iostream>
#include <thread>

void worker(int id) {
    std::cout << "Worker " << id << " is running.\n";
}

int main() {
    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    std::thread t3(worker, 3);

    t1.join();
    t2.join();
    t3.join();

    std::cout << "All workers finished.\n";
    return 0;
}
