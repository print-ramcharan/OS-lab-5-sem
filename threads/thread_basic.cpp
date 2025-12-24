// thread_basic.cpp
#include <iostream>
#include <thread>

void printMessage() {
    std::cout << "Hello from thread!\n";
}

int main() {
    std::thread t(printMessage);  // create thread
    t.join();                     // wait for thread to finish
    std::cout << "Back in main thread.\n";
    return 0;
}
