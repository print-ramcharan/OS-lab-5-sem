// thread_join.cpp
#include <iostream>
#include <thread>
#include <chrono>

void task() {
    std::cout << "Task started...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Task finished.\n";
}

int main() {
    std::thread t(task);
    std::cout << "Waiting for thread to complete...\n";
    t.join();   // main waits here
    std::cout << "Thread joined. Exiting main.\n";
    return 0;
}
