// deadlock_example.cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

std::mutex m1, m2;

void threadA() {
    std::lock_guard<std::mutex> lock1(m1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Thread A locked m1, trying for m2...\n";

    std::lock_guard<std::mutex> lock2(m2); // may deadlock
    std::cout << "Thread A acquired m2.\n";
}

void threadB() {
    std::lock_guard<std::mutex> lock2(m2);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Thread B locked m2, trying for m1...\n";

    std::lock_guard<std::mutex> lock1(m1); // may deadlock
    std::cout << "Thread B acquired m1.\n";
}

int main() {
    std::thread t1(threadA);
    std::thread t2(threadB);

    t1.join();
    t2.join();

    std::cout << "Main finished.\n";
    return 0;
}
